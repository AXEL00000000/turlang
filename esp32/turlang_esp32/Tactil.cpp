#include "Tactil.h"

namespace {

const int UMBRAL_PRESION = 400;   // el Z_THRESHOLD de la biblioteca

// Promedio de las dos lecturas más parecidas de tres.
int mejoresDos(int a, int b, int c) {
    int dab = abs(a - b), dac = abs(a - c), dbc = abs(b - c);
    if (dab <= dac && dab <= dbc) return (a + b) >> 1;
    if (dac <= dab && dac <= dbc) return (a + c) >> 1;
    return (b + c) >> 1;
}

}  // namespace

Tactil::Tactil(int sck, int mosi, int miso, int cs)
    : pinSck(sck), pinMosi(mosi), pinMiso(miso), pinCs(cs) {}

void Tactil::begin() {
    pinMode(pinCs, OUTPUT);
    digitalWrite(pinCs, HIGH);
    pinMode(pinSck, OUTPUT);
    digitalWrite(pinSck, LOW);   // modo SPI 0: reloj en bajo
    pinMode(pinMosi, OUTPUT);
    digitalWrite(pinMosi, LOW);
    pinMode(pinMiso, INPUT);
}

void Tactil::setRotation(int r) {
    rotacion = r % 4;
}

// Modo SPI 0, primero el bit más significativo. El XPT2046 cambia su salida con el
// flanco de bajada y la lee con el de subida; se lee la entrada después de subir.
uint8_t Tactil::transferir8(uint8_t dato) {
    uint8_t r = 0;
    for (int i = 7; i >= 0; --i) {
        digitalWrite(pinMosi, (dato >> i) & 1);
        delayMicroseconds(1);
        digitalWrite(pinSck, HIGH);
        delayMicroseconds(1);
        r = (uint8_t)((r << 1) | (digitalRead(pinMiso) ? 1 : 0));
        digitalWrite(pinSck, LOW);
    }
    return r;
}

uint16_t Tactil::transferir16(uint16_t dato) {
    uint16_t alto = transferir8((uint8_t)(dato >> 8));
    uint16_t bajo = transferir8((uint8_t)(dato & 0xFF));
    return (uint16_t)((alto << 8) | bajo);
}

// La misma secuencia que XPT2046_Touchscreen::update(): cada transferencia regresa
// el resultado del comando anterior.
PuntoTactil Tactil::getPoint() {
    int datos[6] = {0, 0, 0, 0, 0, 0};
    digitalWrite(pinCs, LOW);
    transferir8(0xB1);                              // Z1
    int z1 = transferir16(0xC1) >> 3;               // Z2
    int z = z1 + 4095;
    int z2 = transferir16(0x91) >> 3;               // X
    z -= z2;
    if (z >= UMBRAL_PRESION) {
        transferir16(0x91);                         // la primera X siempre tiene ruido
        datos[0] = transferir16(0xD1) >> 3;
        datos[1] = transferir16(0x91) >> 3;
        datos[2] = transferir16(0xD1) >> 3;
        datos[3] = transferir16(0x91) >> 3;
    }
    datos[4] = transferir16(0xD0) >> 3;             // última Y y apagado
    datos[5] = transferir16(0) >> 3;
    digitalWrite(pinCs, HIGH);

    if (z < UMBRAL_PRESION) return {0, 0, 0};   // sin toque (la biblioteca deja z en 0)
    int x = mejoresDos(datos[0], datos[2], datos[4]);
    int y = mejoresDos(datos[1], datos[3], datos[5]);
    switch (rotacion) {
        case 0:  return {4095 - y, x, z};
        case 1:  return {x, y, z};
        case 2:  return {y, 4095 - x, z};
        default: return {4095 - x, 4095 - y, z};
    }
}

bool Tactil::touched() {
    return getPoint().z >= UMBRAL_PRESION;
}
