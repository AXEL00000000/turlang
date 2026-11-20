#include "Vistas.h"

#include "Pantalla.h"

namespace {

// Barra superior: botones de y = 0 a 21 y la línea gris en y = 23
const int BOTON_Y = 0, BOTON_H = 22;
const int NOMBRE_CARACTERES = 14;
const int SIG_X = 92, SIG_W = 34;
const int PAUSA_X = 130, PAUSA_W = 52;
const int VEL_X = 186, VEL_W = 82;
const int SALIR_X = 272, SALIR_W = 46;
const int BOTONES_X = 90;                        // desde aquí se borran los botones
const int REPETIR_X = 184, REPETIR_W = 64;
const int MENU_X = 252, MENU_W = 66;

// Velocidades: Paso (se avanza con Sig), Lento, Normal, Rápido
const int PASO = 0, VELOCIDADES = 4;
const char* const NOMBRE_VELOCIDAD[VELOCIDADES] = {"Vel: Paso", "Vel: Lento", "Vel: Normal",
                                                   "Vel: Rapido"};
const int ESPERA_LINEA[VELOCIDADES] = {0, 800, 350, 60};
const int ESPERA_PASO[VELOCIDADES] = {0, 500, 180, 30};

// Vista de programa: código (todo el ancho), franja de variables y consola
const int CODIGO_Y = CONTENIDO_Y;
const int RENGLON = 12, RENGLONES = 10;           // 10 renglones de 12 px: y 26 a 145
const int CODIGO_TEXTO_X = 30;                   // antes van el número de línea y la flecha
const int CONTEXTO = 2;
const int FLECHAS_X = 294, FLECHA_W = 26, FLECHA_H = 30;
const int FLECHA_ARRIBA_Y = CODIGO_Y;
const int FLECHA_ABAJO_Y = CODIGO_Y + RENGLONES * RENGLON - FLECHA_H;
const int SALTO_FLECHA = 3;                      // líneas que recorre cada flecha

const int VARS_LINEA_Y = 147;                    // línea gris sobre la franja
const int VARS_Y = 149, VARS_H = 22;             // y 149 a 170
const int VARS_TAMANO = 2, VARS_LETRA = 6 * VARS_TAMANO;   // letra de la franja
const int VARS_TEXTO_Y = VARS_Y + (VARS_H - 8 * VARS_TAMANO) / 2;
const size_t VARS_NOMBRE_MAX = 10, VARS_VALOR_MAX = 10;
const int AMPLIAR_X = 250, AMPLIAR_W = 68;

const int CONSOLA_LINEA_Y = 172;                 // línea gris sobre la consola
const int CONSOLA_Y = 174, CONSOLA_RENGLON = 11, CONSOLA_LINEAS = 6;   // y 174 a 239
const int CONSOLA_CARACTERES = 53;

// Lista completa de variables (Ampliar)
const int LISTA_ARRIBA_X = 170, LISTA_ABAJO_X = 214, LISTA_FLECHA_W = 40;
const int CERRAR_X = 258, CERRAR_W = 60;
const int LISTA_Y = CONTENIDO_Y + 2, LISTA_RENGLON = 19;
const int LISTA_RENGLONES = (ALTO - LISTA_Y) / LISTA_RENGLON;   // 11
const size_t LISTA_CARACTERES = ANCHO / 12 - 1;                 // 25 de tamaño 2

// Vista de máquina
const int ENCABEZADO_Y = 30;
const int REGLA_Y = 48;
const int CASILLAS = 11, CASILLA_W = 28, CASILLA_H = 36;
const int CINTA_X = (ANCHO - CASILLAS * CASILLA_W) / 2, CINTA_Y = 80;
const int CABEZAL_Y = 122;
const int RESULTADO_Y = 170;
const char SIN_DIBUJAR = '\1';

std::string recortarEspacios(const std::string& t) {
    size_t inicio = t.find_first_not_of(' ');
    if (inicio == std::string::npos) return "";
    size_t fin = t.find_last_not_of(' ');
    return t.substr(inicio, fin - inicio + 1);
}

// Línea del fuente sin comentario y sin espacios a los lados.
std::string limpia(const std::string& linea) {
    size_t comentario = linea.find("//");
    return recortarEspacios(comentario == std::string::npos ? linea : linea.substr(0, comentario));
}

bool empiezaCon(const std::string& t, const char* prefijo) {
    return t.compare(0, strlen(prefijo), prefijo) == 0;
}

// Primera palabra después de la palabra clave (por ejemplo, q0 en "state q0 {").
std::string palabraTras(const std::string& t, size_t largoClave) {
    std::string resto = recortarEspacios(t.substr(largoClave));
    size_t fin = resto.find_first_of(" {");
    return fin == std::string::npos ? resto : resto.substr(0, fin);
}

}  // namespace

// ============================================================ barra superior

void BarraSuperior::reiniciar() {
    pausa = false;
    salir = false;
    sig = false;
    fin = false;
}

void BarraSuperior::receptor(ReceptorToques* r) {
    receptorToques = r;
}

void BarraSuperior::dibujar(const std::string& nombrePrograma) {
    nombre = nombrePrograma;
    fin = false;
    redibujar();
}

void BarraSuperior::redibujar() {
    tft.fillRect(0, 0, ANCHO, BARRA_ALTO - 1, COLOR_FONDO);
    escribir(4, 7, recortar(aAscii(nombre), NOMBRE_CARACTERES), COLOR_TEXTO, 1);
    tft.drawFastHLine(0, BARRA_ALTO - 1, ANCHO, COLOR_GRIS);
    if (fin) {
        boton(REPETIR_X, BOTON_Y, REPETIR_W, BOTON_H, "Repetir", COLOR_AZUL, 1);
        boton(MENU_X, BOTON_Y, MENU_W, BOTON_H, "Menu", COLOR_AZUL, 1);
    } else {
        dibujarBotones();
    }
}

void BarraSuperior::dibujarBotones() {
    if (velocidad == PASO) {
        boton(SIG_X, BOTON_Y, SIG_W, BOTON_H, "Sig", pausa ? COLOR_GRIS_OSCURO : COLOR_AZUL, 1);
    } else {
        tft.fillRect(SIG_X, BOTON_Y, SIG_W, BOTON_H, COLOR_FONDO);
    }
    boton(PAUSA_X, BOTON_Y, PAUSA_W, BOTON_H, pausa ? "Seguir" : "Pausa",
          pausa ? COLOR_AMBAR_OSCURO : COLOR_GRIS_OSCURO, 1);
    boton(VEL_X, BOTON_Y, VEL_W, BOTON_H, NOMBRE_VELOCIDAD[velocidad], COLOR_GRIS_OSCURO, 1);
    boton(SALIR_X, BOTON_Y, SALIR_W, BOTON_H, "Salir", COLOR_GRIS_OSCURO, 1);
}

void BarraSuperior::dibujarFin() {
    fin = true;
    tft.fillRect(BOTONES_X, 0, ANCHO - BOTONES_X, BARRA_ALTO - 1, COLOR_FONDO);
    boton(REPETIR_X, BOTON_Y, REPETIR_W, BOTON_H, "Repetir", COLOR_AZUL, 1);
    boton(MENU_X, BOTON_Y, MENU_W, BOTON_H, "Menu", COLOR_AZUL, 1);
    if (receptorToques != nullptr) receptorToques->controlesCambio();
}

bool BarraSuperior::atender(int x, int y, bool conControles) {
    if (y >= BARRA_ALTO) return false;
    if (fin) return true;
    bool cambio = false;
    if (tocado(SIG_X, BOTON_Y, SIG_W, BOTON_H, x, y)) {
        if (conControles && velocidad == PASO && !pausa) sig = true;
    } else if (tocado(PAUSA_X, BOTON_Y, PAUSA_W, BOTON_H, x, y)) {
        if (conControles) {
            pausa = !pausa;
            cambio = true;
        }
    } else if (tocado(VEL_X, BOTON_Y, VEL_W, BOTON_H, x, y)) {
        velocidad = (velocidad + 1) % VELOCIDADES;
        sig = false;
        cambio = true;
    } else if (tocado(SALIR_X, BOTON_Y, SALIR_W, BOTON_H, x, y)) {
        salir = true;
        pausa = false;
    }
    if (cambio) {
        dibujarBotones();
        if (receptorToques != nullptr) receptorToques->controlesCambio();
    }
    return true;
}

void BarraSuperior::atenderToque(int x, int y) {
    if (!atender(x, y, true) && receptorToques != nullptr) {
        receptorToques->toqueContenido(x, y);
    }
}

void BarraSuperior::esperar(int ms) {
    unsigned long inicio = millis();
    while (!salir) {
        int x, y;
        if (leerToque(x, y)) {
            atenderToque(x, y);
        }
        if (salir) return;
        if (!pausa) {
            if (velocidad == PASO) {
                if (sig) {
                    sig = false;
                    return;
                }
            } else if ((long)(millis() - inicio) >= ms) {
                return;
            }
        }
        delay(15);
    }
}

void BarraSuperior::revisar() {
    if (millis() - ultimaRevision < 15) return;
    ultimaRevision = millis();
    int x, y;
    if (leerToque(x, y)) {
        atenderToque(x, y);
    }
    while (pausa && !salir) {   // no regresa hasta Seguir o Salir
        if (leerToque(x, y)) {
            atenderToque(x, y);
        }
        delay(15);
    }
}

bool BarraSuperior::esperarFin() {
    while (true) {
        int x, y;
        if (leerToque(x, y)) {
            if (tocado(REPETIR_X, BOTON_Y, REPETIR_W, BOTON_H, x, y)) return true;
            if (tocado(MENU_X, BOTON_Y, MENU_W, BOTON_H, x, y)) return false;
            if (y >= BARRA_ALTO && receptorToques != nullptr) receptorToques->toqueContenido(x, y);
        }
        delay(15);
    }
}

int BarraSuperior::esperaLinea() const { return ESPERA_LINEA[velocidad]; }
int BarraSuperior::esperaPaso() const { return ESPERA_PASO[velocidad]; }
bool BarraSuperior::modoPaso() const { return velocidad == PASO; }
bool BarraSuperior::permiteRecorrer() const { return fin || pausa || velocidad == PASO; }
bool BarraSuperior::salirPedido() const { return salir; }

// ========================================================= vista de programa

void VistaPrograma::cargar(const Compilado& compilado) {
    lineas.clear();
    for (const std::string& linea : compilado.fuente) {
        lineas.push_back(aAscii(linea));
    }
    nombres.clear();
    valores.clear();
    for (const VariableInfo& v : compilado.variables) {
        nombres.push_back(aAscii(v.nombre));
        valores.push_back("---");
    }
    consola.clear();
    ultimaImpresa.clear();
    actual = 0;
    primera = 1;
    cambiada = -1;
    ocultas = 0;
    botonAmpliar = 0;
    flechas = false;
    visible = false;
}

const std::vector<std::string>& VistaPrograma::fuente() const { return lineas; }

std::string VistaPrograma::ultimaLineaConsola() const { return ultimaImpresa; }

void VistaPrograma::mostrar() {
    visible = true;
    botonAmpliar = 0;
    tft.fillRect(0, BARRA_ALTO, ANCHO, ALTO - BARRA_ALTO, COLOR_FONDO);
    tft.drawFastHLine(0, VARS_LINEA_Y, ANCHO, COLOR_GRIS);
    tft.drawFastHLine(0, CONSOLA_LINEA_Y, ANCHO, COLOR_GRIS);
    ajustarVentana();
    dibujarCodigo();
    dibujarVariables();
    dibujarConsola();
}

void VistaPrograma::ocultar() {
    visible = false;
}

// ---------------------------------------------------------------- código

void VistaPrograma::limitarVentana() {
    int ultimaPrimera = (int)lineas.size() - RENGLONES + 1;
    if (primera > ultimaPrimera) primera = ultimaPrimera;
    if (primera < 1) primera = 1;
}

// Deja la línea actual visible con CONTEXTO líneas arriba y abajo.
bool VistaPrograma::ajustarVentana() {
    int anterior = primera;
    if (actual > 0) {
        if (actual - CONTEXTO < primera) primera = actual - CONTEXTO;
        if (actual + CONTEXTO > primera + RENGLONES - 1) primera = actual + CONTEXTO - RENGLONES + 1;
    }
    limitarVentana();
    return primera != anterior;
}

void VistaPrograma::dibujarCodigo() {
    for (int i = 0; i < RENGLONES; ++i) {
        dibujarLineaCodigo(primera + i);
    }
    if (flechas) dibujarFlechas();
}

void VistaPrograma::dibujarLineaCodigo(int linea) {
    int fila = linea - primera;
    if (fila < 0 || fila >= RENGLONES) return;
    int y = CODIGO_Y + fila * RENGLON;
    int ancho = flechas ? FLECHAS_X - 2 : ANCHO;   // con flechas, su columna no se borra
    bool esActual = linea == actual;
    tft.fillRect(0, y, ancho, RENGLON, esActual ? COLOR_AMBAR_OSCURO : COLOR_FONDO);
    if (linea < 1 || linea > (int)lineas.size()) return;

    char numero[12];
    snprintf(numero, sizeof numero, "%3d", linea);
    escribir(2, y + 2, numero, COLOR_GRIS, 1);
    if (esActual) {
        escribir(22, y + 2, ">", COLOR_AMBAR, 1);
    }
    size_t caracteres = (size_t)(ancho - CODIGO_TEXTO_X) / 6;
    escribir(CODIGO_TEXTO_X, y + 2, recortar(lineas[linea - 1], caracteres), COLOR_TEXTO, 1);
}

void VistaPrograma::dibujarFlechas() {
    tft.fillRect(FLECHAS_X - 2, CODIGO_Y, ANCHO - FLECHAS_X + 2, RENGLONES * RENGLON, COLOR_FONDO);
    botonFlecha(FLECHAS_X, FLECHA_ARRIBA_Y, FLECHA_W, FLECHA_H, true);
    botonFlecha(FLECHAS_X, FLECHA_ABAJO_Y, FLECHA_W, FLECHA_H, false);
}

void VistaPrograma::lineaActual(int linea) {
    int anterior = actual;
    actual = linea;
    if (!visible) return;
    if (ajustarVentana()) {
        dibujarCodigo();
    } else {
        dibujarLineaCodigo(anterior);
        dibujarLineaCodigo(actual);
    }
}

void VistaPrograma::permitirRecorrer(bool permitir) {
    if (permitir == flechas) return;
    flechas = permitir;
    if (visible) dibujarCodigo();   // sin flechas, las líneas vuelven a ocupar todo el ancho
}

void VistaPrograma::tocarFlechas(int x, int y) {
    if (!flechas || !visible) return;
    int anterior = primera;
    if (tocado(FLECHAS_X, FLECHA_ARRIBA_Y, FLECHA_W, FLECHA_H, x, y)) {
        primera -= SALTO_FLECHA;
    } else if (tocado(FLECHAS_X, FLECHA_ABAJO_Y, FLECHA_W, FLECHA_H, x, y)) {
        primera += SALTO_FLECHA;
    } else {
        return;
    }
    limitarVentana();
    if (primera != anterior) {
        for (int i = 0; i < RENGLONES; ++i) dibujarLineaCodigo(primera + i);
    }
}

// ------------------------------------------------------------- variables

// Un renglón: nombre=valor, la que cambió al último primero y en azul. Si no caben
// todas, al final va el botón "Ampliar +N".
void VistaPrograma::dibujarVariables() {
    std::vector<int> orden;
    if (cambiada >= 0) orden.push_back(cambiada);
    for (int i = 0; i < (int)nombres.size(); ++i) {
        if (i != cambiada) orden.push_back(i);
    }
    std::vector<std::string> textos;
    size_t todas = 0;
    for (int i : orden) {
        textos.push_back(recortar(nombres[i], VARS_NOMBRE_MAX) + "=" +
                         recortar(aAscii(valores[i]), VARS_VALOR_MAX));
        todas += textos.back().size() + (textos.size() > 1 ? 1 : 0);
    }

    const size_t sinBoton = (size_t)(ANCHO - 4) / VARS_LETRA;
    const size_t conBoton = (size_t)(AMPLIAR_X - 6) / VARS_LETRA;
    size_t mostradas = textos.size();
    if (todas > sinBoton) {
        mostradas = 0;
        size_t usado = 0;
        while (mostradas < textos.size()) {
            size_t necesita = textos[mostradas].size() + (mostradas > 0 ? 1 : 0);
            if (usado + necesita > conBoton) break;
            usado += necesita;
            ++mostradas;
        }
        if (mostradas == 0) {
            textos[0] = recortar(textos[0], conBoton);
            mostradas = 1;
        }
    }
    ocultas = (int)(textos.size() - mostradas);

    // Cada texto pinta su propio fondo; después se borra lo que sobra del renglón.
    int x = 2;
    for (size_t k = 0; k < mostradas; ++k) {
        std::string t = (k > 0 ? " " : "") + textos[k];
        uint16_t color = orden[k] == cambiada ? COLOR_AZUL : COLOR_TEXTO;
        escribirConFondo(x, VARS_TEXTO_Y, t, color, COLOR_FONDO, VARS_TAMANO);
        x += VARS_LETRA * (int)t.size();
    }
    if (nombres.empty()) {
        escribir(x, VARS_TEXTO_Y + 4, "(sin variables)", COLOR_GRIS, 1);
        x += 6 * 15;
    }
    int limite = ocultas > 0 ? AMPLIAR_X - 1 : ANCHO;
    if (x < limite) tft.fillRect(x, VARS_Y, limite - x, VARS_H, COLOR_FONDO);

    if (ocultas > 0 && ocultas != botonAmpliar) {
        char etiqueta[24];
        snprintf(etiqueta, sizeof etiqueta, "Ampliar +%d", ocultas);
        boton(AMPLIAR_X, VARS_Y, AMPLIAR_W, VARS_H, etiqueta, COLOR_GRIS_OSCURO, 1);
    }
    botonAmpliar = ocultas;
}

void VistaPrograma::variableCambio(const std::string& nombre, const std::string& valor) {
    std::string ascii = aAscii(nombre);
    for (int i = 0; i < (int)nombres.size(); ++i) {
        if (nombres[i] != ascii) continue;
        valores[i] = valor;
        cambiada = i;
        if (visible) dibujarVariables();
        return;
    }
}

bool VistaPrograma::tocaAmpliar(int x, int y) const {
    return visible && ocultas > 0 && tocado(AMPLIAR_X, VARS_Y, AMPLIAR_W, VARS_H, x, y);
}

void VistaPrograma::ampliar() {
    // Renglones de la lista: "nombre = valor" sin recortar; lo que no cabe sigue
    // en el renglón de abajo, con sangría.
    std::vector<LineaConsola> renglones;
    for (int i = 0; i < (int)nombres.size(); ++i) {
        std::string t = nombres[i] + " = " + aAscii(valores[i]);
        uint16_t color = i == cambiada ? COLOR_AZUL : COLOR_TEXTO;
        size_t inicio = 0;
        size_t ancho = LISTA_CARACTERES;
        do {
            renglones.push_back({(inicio > 0 ? "  " : "") + t.substr(inicio, ancho), color});
            inicio += ancho;
            ancho = LISTA_CARACTERES - 2;
        } while (inicio < t.size());
    }
    int total = (int)renglones.size();
    bool conFlechas = total > LISTA_RENGLONES;
    int desde = 0;

    tft.fillScreen(COLOR_FONDO);
    escribir(4, 4, "Variables", COLOR_TEXTO, 2);
    if (conFlechas) {
        botonFlecha(LISTA_ARRIBA_X, BOTON_Y, LISTA_FLECHA_W, BOTON_H, true);
        botonFlecha(LISTA_ABAJO_X, BOTON_Y, LISTA_FLECHA_W, BOTON_H, false);
    }
    boton(CERRAR_X, BOTON_Y, CERRAR_W, BOTON_H, "Cerrar", COLOR_AZUL, 1);
    tft.drawFastHLine(0, BARRA_ALTO - 1, ANCHO, COLOR_GRIS);

    bool dibujar = true;
    while (true) {
        if (dibujar) {
            tft.fillRect(0, BARRA_ALTO, ANCHO, ALTO - BARRA_ALTO, COLOR_FONDO);
            for (int k = 0; k < LISTA_RENGLONES && desde + k < total; ++k) {
                const LineaConsola& r = renglones[desde + k];
                escribir(4, LISTA_Y + k * LISTA_RENGLON, r.texto, r.color, 2);
            }
            dibujar = false;
        }
        int x, y;
        if (!leerToque(x, y)) {
            delay(15);
            continue;
        }
        if (tocado(CERRAR_X, BOTON_Y, CERRAR_W, BOTON_H, x, y)) break;
        if (!conFlechas) continue;
        int anterior = desde;
        if (tocado(LISTA_ARRIBA_X, BOTON_Y, LISTA_FLECHA_W, BOTON_H, x, y)) {
            desde -= LISTA_RENGLONES - 1;
        } else if (tocado(LISTA_ABAJO_X, BOTON_Y, LISTA_FLECHA_W, BOTON_H, x, y)) {
            desde += LISTA_RENGLONES - 1;
        }
        if (desde > total - LISTA_RENGLONES) desde = total - LISTA_RENGLONES;
        if (desde < 0) desde = 0;
        dibujar = desde != anterior;
    }
    visible = false;   // quien la llamó vuelve a mostrar la barra y la vista
}

// --------------------------------------------------------------- consola

void VistaPrograma::imprimir(const std::string& texto, uint16_t color) {
    Serial.println(texto.c_str());
    ultimaImpresa = texto;

    // Se parte en renglones del ancho de la pantalla.
    std::string ascii = aAscii(texto);
    size_t inicio = 0;
    do {
        consola.push_back({ascii.substr(inicio, CONSOLA_CARACTERES), color});
        inicio += CONSOLA_CARACTERES;
    } while (inicio < ascii.size());
    if (consola.size() > (size_t)CONSOLA_LINEAS) {
        consola.erase(consola.begin(), consola.end() - CONSOLA_LINEAS);
    }
    if (visible) dibujarConsola();
}

void VistaPrograma::dibujarConsola() {
    tft.fillRect(0, CONSOLA_Y, ANCHO, ALTO - CONSOLA_Y, COLOR_FONDO);
    for (size_t i = 0; i < consola.size(); ++i) {
        escribir(1, CONSOLA_Y + 1 + (int)i * CONSOLA_RENGLON, consola[i].texto, consola[i].color, 1);
    }
}

// ========================================================== vista de máquina

namespace {

// Estado de la línea dada o de la primera línea hacia arriba que empieza con state.
std::string buscarEstado(const std::vector<std::string>& fuente, int linea) {
    for (int i = linea - 1; i >= 0 && i < (int)fuente.size(); --i) {
        std::string t = limpia(fuente[i]);
        if (empiezaCon(t, "state")) return palabraTras(t, 5);
    }
    return "?";
}

// Estado inicial: el start de la máquina con ese nombre.
std::string buscarInicial(const std::vector<std::string>& fuente, const std::string& maquina) {
    bool dentro = false;
    for (const std::string& linea : fuente) {
        std::string t = limpia(linea);
        if (empiezaCon(t, "machine")) {
            dentro = palabraTras(t, 7) == maquina;
        } else if (dentro && empiezaCon(t, "start")) {
            return palabraTras(t, 5);
        }
    }
    return "?";
}

// Regla del estado (que empieza en la línea dada) que se aplica al símbolo leído:
// primero la de su propio símbolo; si no hay, la del comodín (excepto con blank).
// Vacía si ninguna se aplica: la máquina rechaza.
std::string buscarRegla(const std::vector<std::string>& fuente, int lineaEstado, char simbolo) {
    std::string comodin;
    int desde = lineaEstado;   // índice de la línea siguiente a la del estado
    for (int i = lineaEstado - 1; i >= 0 && i < (int)fuente.size(); --i) {
        if (empiezaCon(limpia(fuente[i]), "state")) {
            desde = i + 1;
            break;
        }
    }
    for (int i = desde; i < (int)fuente.size(); ++i) {
        std::string t = limpia(fuente[i]);
        if (t.empty()) continue;
        if (t[0] == '}' || empiezaCon(t, "state")) break;
        size_t flecha = t.find("->");
        if (flecha == std::string::npos) continue;
        std::string lee = recortarEspacios(t.substr(0, flecha));
        if (lee == "*") {
            if (simbolo != ' ' && comodin.empty()) comodin = t;
        } else if ((lee == "blank" && simbolo == ' ') || (lee.size() == 1 && lee[0] == simbolo)) {
            return t;
        }
    }
    return comodin;
}

}  // namespace

void VistaMaquina::inicio(const std::string& nombreMaquina, const std::string& cinta, int cabezal,
                          int limiteMaquina, const std::vector<std::string>& lineasFuente) {
    fuente = &lineasFuente;
    nombre = aAscii(nombreMaquina);
    estado = buscarInicial(lineasFuente, nombre);
    regla = "(estado inicial)";
    limite = limiteMaquina;
    pasos = 0;
    for (int k = 0; k < CASILLAS; ++k) mostrado[k] = SIN_DIBUJAR;

    tft.fillRect(0, BARRA_ALTO, ANCHO, ALTO - BARRA_ALTO, COLOR_FONDO);
    dibujarEncabezado();
    dibujarRegla();
    dibujarCinta(aAscii(cinta), cabezal);

    // Cabezal: triángulo bajo la casilla central.
    int centro = CINTA_X + (CASILLAS / 2) * CASILLA_W + CASILLA_W / 2;
    tft.fillTriangle(centro, CABEZAL_Y, centro - 9, CABEZAL_Y + 14, centro + 9, CABEZAL_Y + 14,
                     COLOR_AMBAR);
}

void VistaMaquina::paso(const std::string& cinta, int cabezal, int linea) {
    ++pasos;
    char simbolo = cabezal >= 0 && cabezal < (int)cinta.size() ? cinta[cabezal] : ' ';
    std::string nuevaRegla = "(sin regla: rechaza)";
    if (fuente != nullptr) {
        estado = buscarEstado(*fuente, linea);
        std::string encontrada = buscarRegla(*fuente, linea, simbolo);
        if (!encontrada.empty()) nuevaRegla = encontrada;
    }
    dibujarEncabezado();
    if (nuevaRegla != regla) {
        regla = nuevaRegla;
        dibujarRegla();
    }
    dibujarCinta(aAscii(cinta), cabezal);
}

void VistaMaquina::dibujarEncabezado() {
    char pasoTexto[32];
    snprintf(pasoTexto, sizeof pasoTexto, "paso %d/%d", pasos, limite);
    std::string texto = "Maquina " + nombre + "   estado " + estado + "   " + pasoTexto;
    tft.fillRect(0, ENCABEZADO_Y - 2, ANCHO, 12, COLOR_FONDO);
    escribir(2, ENCABEZADO_Y, recortar(texto, 53), COLOR_TEXTO, 1);
}

void VistaMaquina::dibujarRegla() {
    tft.fillRect(0, REGLA_Y - 2, ANCHO, 20, COLOR_FONDO);
    if (regla.empty()) return;
    escribir(2, REGLA_Y, recortar(regla, 26), COLOR_TEXTO, 2);
}

void VistaMaquina::dibujarCinta(const std::string& cinta, int cabezal) {
    for (int k = 0; k < CASILLAS; ++k) {
        long i = (long)cabezal - CASILLAS / 2 + k;
        char simbolo = i >= 0 && i < (long)cinta.size() ? cinta[i] : ' ';
        if (simbolo != mostrado[k]) {
            dibujarCasilla(k, simbolo);
        }
    }
}

void VistaMaquina::dibujarCasilla(int k, char simbolo) {
    mostrado[k] = simbolo;
    int x = CINTA_X + k * CASILLA_W;
    tft.fillRect(x, CINTA_Y, CASILLA_W, CASILLA_H, COLOR_FONDO);
    if (k == CASILLAS / 2) {
        for (int g = 0; g < 3; ++g) {
            tft.drawRect(x + g, CINTA_Y + g, CASILLA_W - 2 * g, CASILLA_H - 2 * g, COLOR_AMBAR);
        }
    } else {
        tft.drawRect(x, CINTA_Y, CASILLA_W, CASILLA_H, COLOR_GRIS);
    }
    if (simbolo != ' ') {
        escribir(x + (CASILLA_W - 12) / 2, CINTA_Y + (CASILLA_H - 16) / 2, std::string(1, simbolo),
                 COLOR_TEXTO, 2);
    }
}

void VistaMaquina::fin(bool acepto, const std::string& cinta) {
    tft.fillRect(0, RESULTADO_Y - 4, ANCHO, ALTO - RESULTADO_Y + 4, COLOR_FONDO);
    escribir(8, RESULTADO_Y, acepto ? "ACEPTADA" : "RECHAZADA", acepto ? COLOR_AZUL : COLOR_GRIS, 2);
    escribir(8, RESULTADO_Y + 26, "Cinta final:", COLOR_GRIS, 1);
    std::string final = cinta.empty() ? "(vacia)" : recortar(aAscii(cinta), 25);
    escribir(8, RESULTADO_Y + 38, final, COLOR_AZUL, 2);
}

void VistaMaquina::esperarResultado(BarraSuperior& barra, int ms) {
    if (barra.modoPaso()) {
        barra.esperar(0);   // hasta Sig
        return;
    }
    unsigned long inicio = millis();
    while ((long)(millis() - inicio) < ms) {
        int x, y;
        if (leerToque(x, y)) {
            barra.atender(x, y, true);
            return;
        }
        delay(15);
    }
}
