#pragma once

// Pantalla ILI9341 y táctil XPT2046: objetos, colores y funciones básicas.
// Los pines están en Hardware.h. La pantalla usa el bus SPI principal (VSPI); el
// táctil se lee por software en sus propios pines; HSPI queda para la SD.

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include <string>

#include "Tactil.h"

extern Adafruit_ILI9341 tft;
extern Tactil ts;

const int ANCHO = 320;
const int ALTO = 240;

// Barra superior: y = 0 a 23 (la línea gris que la cierra va en y = 23).
// El contenido de las vistas empieza en y = 26.
const int BARRA_ALTO = 24;
const int CONTENIDO_Y = 26;

// Colores (RGB565)
const uint16_t COLOR_FONDO = ILI9341_BLACK;
const uint16_t COLOR_TEXTO = ILI9341_WHITE;
const uint16_t COLOR_AMBAR = 0xFD20;          // lo actual
const uint16_t COLOR_AMBAR_OSCURO = 0x5180;   // fondo de la línea actual
const uint16_t COLOR_AZUL = 0x041F;           // el resultado
const uint16_t COLOR_GRIS = 0x7BEF;           // bordes y textos secundarios
const uint16_t COLOR_GRIS_OSCURO = 0x2945;    // fondo de botones y teclas
const uint16_t COLOR_ROJO = ILI9341_RED;      // errores

// Inicia el bus SPI principal, la pantalla y el táctil.
void iniciarPantalla();

// Un toque nuevo en coordenadas de pantalla. No acepta otro hasta que se suelte.
bool leerToque(int& x, int& y);

// true mientras el dedo sigue sobre la pantalla.
bool tocando();

// Espera a que se suelte el dedo (máximo 2 s).
void esperarSoltar();

bool tocado(int x, int y, int w, int h, int tx, int ty);

// Botón con el texto centrado.
void boton(int x, int y, int w, int h, const char* texto, uint16_t fondo, int tamano);

// Botón con un triángulo hacia arriba o hacia abajo (flechas para recorrer).
void botonFlecha(int x, int y, int w, int h, bool arriba);

// Texto en la posición dada, con fondo transparente.
void escribir(int x, int y, const std::string& texto, uint16_t color, int tamano);

// Texto que pinta también su fondo: reemplaza lo anterior sin borrar antes (sin parpadeo).
void escribirConFondo(int x, int y, const std::string& texto, uint16_t color, uint16_t fondo,
                      int tamano);

// Solo ASCII: vocales con acento y ñ sin acento; otro carácter fuera de ASCII, '?'.
std::string aAscii(const std::string& texto);

// Si el texto pasa de maximo caracteres, se recorta y termina en '~'.
std::string recortar(const std::string& texto, size_t maximo);
