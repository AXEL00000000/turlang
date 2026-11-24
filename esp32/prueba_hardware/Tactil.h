#pragma once

// Táctil XPT2046 leído con SPI por software (bit-bang) en sus propios pines, para
// dejar el bus HSPI libre para la SD.
//
// Da los mismos valores crudos que la biblioteca XPT2046_Touchscreen (mismas
// lecturas, mismo promedio y misma rotación), así la calibración de Hardware.h
// sigue sirviendo. Hay una copia idéntica en esp32/prueba_hardware.

#include <Arduino.h>

struct PuntoTactil {
    int x;
    int y;
    int z;   // presión; 0 si no se toca
};

class Tactil {
public:
    Tactil(int sck, int mosi, int miso, int cs);

    void begin();
    void setRotation(int rotacion);

    bool touched();          // presión mayor o igual al umbral de la biblioteca (400)
    PuntoTactil getPoint();  // lectura nueva

private:
    int pinSck, pinMosi, pinMiso, pinCs;
    int rotacion = 1;

    uint8_t transferir8(uint8_t dato);
    uint16_t transferir16(uint16_t dato);
};
