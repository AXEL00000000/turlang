#include "Menu.h"

#include <SD.h>
#include <SPI.h>
#include <algorithm>

#include "Hardware.h"
#include "Pantalla.h"
#include "Programas.h"

namespace {

const int POR_PAGINA = 6;
const int LISTA_X = 2, LISTA_W = ANCHO - 4, LISTA_Y = CONTENIDO_Y, BOTON_ALTO = 34;
const int FUENTE_X = 96, FUENTE_Y = 9;     // "SD" o "Interna", junto al título
const int ANTERIOR_X = 150, SIGUIENTE_X = 236, PAGINA_W = 82, PAGINA_Y = 0, PAGINA_H = 22;
const size_t MAXIMO_TURC = 200 * 1024;     // un .turc más grande se toma como dañado

SPIClass busSD(HSPI);
bool sdLista = false;

bool terminaEnTurc(std::string nombre) {
    std::transform(nombre.begin(), nombre.end(), nombre.begin(), ::tolower);
    return nombre.size() > 5 && nombre.compare(nombre.size() - 5, 5, ".turc") == 0;
}

// Archivos .turc de la raíz de la SD, ordenados por nombre.
std::vector<ProgramaDisponible> listarSD() {
    std::vector<ProgramaDisponible> lista;
    File raiz = SD.open("/");
    if (!raiz) return lista;
    File archivo = raiz.openNextFile();
    while (archivo) {
        std::string nombre = archivo.name();
        if (!nombre.empty() && nombre[0] == '/') nombre.erase(0, 1);
        // Los que empiezan con '.' son ocultos (por ejemplo, los "._" de macOS).
        if (!archivo.isDirectory() && !nombre.empty() && nombre[0] != '.' && terminaEnTurc(nombre)) {
            lista.push_back({nombre.substr(0, nombre.size() - 5), "/" + nombre, nullptr});
        }
        archivo.close();
        archivo = raiz.openNextFile();
    }
    raiz.close();
    std::sort(lista.begin(), lista.end(),
              [](const ProgramaDisponible& a, const ProgramaDisponible& b) { return a.nombre < b.nombre; });
    return lista;
}

void dibujarMenu(const std::vector<ProgramaDisponible>& programas, bool desdeSD, int pagina,
                 int paginas) {
    tft.fillScreen(COLOR_FONDO);
    escribir(6, 4, "TurLang", COLOR_TEXTO, 2);
    escribir(FUENTE_X, FUENTE_Y, desdeSD ? "SD" : "Interna", COLOR_GRIS, 1);
    if (paginas > 1) {
        boton(ANTERIOR_X, PAGINA_Y, PAGINA_W, PAGINA_H, "Anterior",
              pagina > 0 ? COLOR_GRIS_OSCURO : COLOR_FONDO, 1);
        boton(SIGUIENTE_X, PAGINA_Y, PAGINA_W, PAGINA_H, "Siguiente",
              pagina < paginas - 1 ? COLOR_GRIS_OSCURO : COLOR_FONDO, 1);
    }
    tft.drawFastHLine(0, BARRA_ALTO - 1, ANCHO, COLOR_GRIS);
    for (int i = 0; i < POR_PAGINA; ++i) {
        int indice = pagina * POR_PAGINA + i;
        if (indice >= (int)programas.size()) break;
        int y = LISTA_Y + i * BOTON_ALTO;
        tft.fillRoundRect(LISTA_X, y, LISTA_W, BOTON_ALTO - 2, 4, COLOR_GRIS_OSCURO);
        tft.drawRoundRect(LISTA_X, y, LISTA_W, BOTON_ALTO - 2, 4, COLOR_GRIS);
        escribir(LISTA_X + 10, y + 9, recortar(aAscii(programas[indice].nombre), 25), COLOR_TEXTO, 2);
    }
    if (programas.empty()) {
        escribir(LISTA_X + 10, LISTA_Y + 9, "(no hay programas)", COLOR_GRIS, 2);
    }
}

}  // namespace

bool iniciarSD() {
    pinMode(PIN_SD_CS, OUTPUT);
    digitalWrite(PIN_SD_CS, HIGH);
    busSD.begin(PIN_SD_SCK, PIN_SD_MISO, PIN_SD_MOSI, PIN_SD_CS);
    sdLista = SD.begin(PIN_SD_CS, busSD, 4000000);
    return sdLista;
}

std::vector<ProgramaDisponible> listarProgramas(bool& desdeSD) {
    if (sdLista) {
        std::vector<ProgramaDisponible> lista = listarSD();
        if (!lista.empty()) {
            desdeSD = true;
            return lista;
        }
    }
    desdeSD = false;
    std::vector<ProgramaDisponible> lista;
    for (int i = 0; i < NUM_PROGRAMAS; ++i) {
        lista.push_back({PROGRAMAS[i].nombre, "", PROGRAMAS[i].turc});
    }
    return lista;
}

bool cargarPrograma(const ProgramaDisponible& programa, std::string& texto, std::string& error) {
    if (programa.incrustado != nullptr) {
        texto = programa.incrustado;
        return true;
    }
    File archivo = SD.open(programa.ruta.c_str());
    if (!archivo) {
        error = "no se pudo abrir " + programa.ruta + " en la SD";
        return false;
    }
    if ((size_t)archivo.size() > MAXIMO_TURC) {
        archivo.close();
        error = "archivo demasiado grande";
        return false;
    }
    texto.clear();
    texto.reserve(archivo.size());
    char bloque[256];
    while (archivo.available()) {
        int leidos = archivo.read((uint8_t*)bloque, sizeof bloque);
        if (leidos <= 0) break;
        for (int i = 0; i < leidos; ++i) {
            if (bloque[i] != '\r') texto += bloque[i];   // por si se copió con fin de línea CRLF
        }
    }
    archivo.close();
    return true;
}

int elegirPrograma(const std::vector<ProgramaDisponible>& programas, bool desdeSD) {
    int paginas = ((int)programas.size() + POR_PAGINA - 1) / POR_PAGINA;
    if (paginas < 1) paginas = 1;
    int pagina = 0;
    dibujarMenu(programas, desdeSD, pagina, paginas);
    while (true) {
        int x, y;
        if (!leerToque(x, y)) {
            delay(15);
            continue;
        }
        if (paginas > 1 && tocado(ANTERIOR_X, PAGINA_Y, PAGINA_W, PAGINA_H, x, y) && pagina > 0) {
            dibujarMenu(programas, desdeSD, --pagina, paginas);
            continue;
        }
        if (paginas > 1 && tocado(SIGUIENTE_X, PAGINA_Y, PAGINA_W, PAGINA_H, x, y) &&
            pagina < paginas - 1) {
            dibujarMenu(programas, desdeSD, ++pagina, paginas);
            continue;
        }
        for (int i = 0; i < POR_PAGINA; ++i) {
            int indice = pagina * POR_PAGINA + i;
            if (indice >= (int)programas.size()) break;
            if (tocado(LISTA_X, LISTA_Y + i * BOTON_ALTO, LISTA_W, BOTON_ALTO - 2, x, y)) {
                return indice;
            }
        }
    }
}

void mostrarError(const std::string& titulo, const std::string& mensaje) {
    tft.fillScreen(COLOR_FONDO);
    escribir(6, 5, recortar(aAscii(titulo), 26), COLOR_TEXTO, 2);
    escribir(6, 40, recortar(aAscii(mensaje), 53), COLOR_ROJO, 1);
    escribir(6, 60, "Toca la pantalla para volver al menu", COLOR_GRIS, 1);
    int x, y;
    while (!leerToque(x, y)) {
        delay(15);
    }
}
