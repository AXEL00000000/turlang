#pragma once

// Barra superior, vista de programa y vista de máquina (pantalla de 320 x 240).

#include <Arduino.h>
#include <string>
#include <vector>

#include "src/runtime/Turc.h"

// ------------------------------------------------------------ barra superior

// Quien atiende los toques fuera de la barra mientras la barra espera.
class ReceptorToques {
public:
    virtual ~ReceptorToques() {}
    virtual void toqueContenido(int x, int y) = 0;   // toque debajo de la barra
    virtual void controlesCambio() = 0;              // cambió la pausa, la velocidad o el fin
};

// y = 0 a 23: nombre del programa y los botones Sig, Pausa/Seguir, Vel y Salir.
class BarraSuperior {
public:
    void reiniciar();                          // sin pausa ni salida; la velocidad se conserva
    void dibujar(const std::string& nombre);   // barra con Sig, Pausa, Vel y Salir
    void dibujarFin();                         // en lugar de los botones: Repetir y Menu
    void redibujar();                          // vuelve a dibujar la barra que estaba

    void receptor(ReceptorToques* r);          // nullptr: los toques fuera de la barra se ignoran

    // Espera ms milisegundos revisando el táctil cada ~15 ms. En modo Paso espera
    // hasta Sig en lugar de ms. Con Pausa no regresa hasta Seguir o Salir; con
    // Salir regresa enseguida.
    void esperar(int ms);

    // Revisa el táctil sin esperar (como mucho cada 15 ms) y atiende los toques.
    // Con Pausa no regresa hasta Seguir o Salir.
    void revisar();

    // Atiende un toque. conControles = false: Pausa y Sig no hacen nada (teclado).
    // Regresa true si el toque cayó en la barra.
    bool atender(int x, int y, bool conControles);

    // Después de dibujarFin: espera Repetir (true) o Menu (false).
    bool esperarFin();

    int esperaLinea() const;   // espera por línea del programa, según la velocidad
    int esperaPaso() const;    // espera por paso de máquina
    bool modoPaso() const;     // velocidad Paso: se avanza con Sig
    bool permiteRecorrer() const;   // en pausa, en modo Paso o al terminar
    bool salirPedido() const;

private:
    std::string nombre;
    bool pausa = false;
    bool salir = false;
    bool sig = false;          // se tocó Sig y aún no se usa
    bool fin = false;          // la barra muestra Repetir y Menu
    int velocidad = 0;         // 0 Paso, 1 Lento, 2 Normal, 3 Rápido
    unsigned long ultimaRevision = 0;
    ReceptorToques* receptorToques = nullptr;

    void dibujarBotones();
    void atenderToque(int x, int y);           // barra o contenido
};

// --------------------------------------------------------- vista de programa

class VistaPrograma {
public:
    // Prepara la vista para un programa: variables en ---, consola vacía, sin flecha.
    void cargar(const Compilado& compilado);

    void mostrar();    // dibuja las tres zonas completas y queda visible
    void ocultar();    // otra vista ocupa la pantalla; los cambios se guardan sin dibujar

    void lineaActual(int linea);
    void variableCambio(const std::string& nombre, const std::string& valor);
    void imprimir(const std::string& texto, uint16_t color);   // también al Monitor serie

    // Flechas para recorrer el código (en pausa o en modo Paso).
    void permitirRecorrer(bool permitir);
    void tocarFlechas(int x, int y);

    // Botón "Ampliar +N" de la franja de variables.
    bool tocaAmpliar(int x, int y) const;
    // Lista completa de variables a pantalla completa hasta Cerrar. Al regresar,
    // quien la llamó redibuja la barra y la vista.
    void ampliar();

    std::string ultimaLineaConsola() const;
    const std::vector<std::string>& fuente() const;            // líneas ya en ASCII

private:
    struct LineaConsola {
        std::string texto;
        uint16_t color;
    };

    std::vector<std::string> lineas;        // fuente en ASCII
    std::vector<std::string> nombres;       // variables en el orden de VARS
    std::vector<std::string> valores;       // "---" antes de recibir valor
    std::vector<LineaConsola> consola;      // últimas líneas ya partidas
    std::string ultimaImpresa;
    int actual = 0;                         // línea de la flecha (0: ninguna)
    int primera = 1;                        // primera línea visible del código
    int cambiada = -1;                      // variable que cambió al último (azul, primero)
    int ocultas = 0;                        // variables que no caben en la franja
    int botonAmpliar = 0;                   // N del botón Ampliar ya dibujado (0: ninguno)
    bool flechas = false;                   // flechas visibles
    bool visible = false;

    void dibujarCodigo();
    void dibujarLineaCodigo(int linea);
    void dibujarFlechas();
    void dibujarVariables();
    void dibujarConsola();
    bool ajustarVentana();                  // true si la ventana del código se movió
    void limitarVentana();
};

// ---------------------------------------------------------- vista de máquina

class VistaMaquina {
public:
    // Dibuja el estado inicial: cinta, cabezal y estado start, antes del paso 1.
    void inicio(const std::string& nombre, const std::string& cinta, int cabezal, int limite,
                const std::vector<std::string>& fuente);
    void paso(const std::string& cinta, int cabezal, int linea);
    void fin(bool acepto, const std::string& cinta);

    // Espera ms milisegundos o hasta un toque (los botones de la barra se atienden).
    // En modo Paso espera hasta Sig.
    void esperarResultado(BarraSuperior& barra, int ms);

private:
    const std::vector<std::string>* fuente = nullptr;
    std::string nombre;
    std::string estado;
    std::string regla;
    int limite = 0;
    int pasos = 0;
    char mostrado[11];                      // símbolo dibujado en cada casilla

    void dibujarEncabezado();
    void dibujarRegla();
    void dibujarCinta(const std::string& cinta, int cabezal);
    void dibujarCasilla(int k, char simbolo);
};
