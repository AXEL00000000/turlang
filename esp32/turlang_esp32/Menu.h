#pragma once

// Menú de programas. Si hay SD con archivos .turc en la raíz, la lista sale de ahí;
// si no, de los programas incrustados en Programas.h (respaldo).

#include <string>
#include <vector>

struct ProgramaDisponible {
    std::string nombre;       // sin extensión
    std::string ruta;         // en la SD ("/factorial.turc"); vacía si es incrustado
    const char* incrustado;   // texto del .turc incrustado; nullptr si está en la SD
};

// Inicia la SD en el bus HSPI con los pines de Hardware.h. false si no hay tarjeta.
bool iniciarSD();

// Programas de la SD (ordenados por nombre) o, si no hay SD o no tiene .turc, los
// incrustados. desdeSD indica de dónde salieron.
std::vector<ProgramaDisponible> listarProgramas(bool& desdeSD);

// Texto del .turc de un programa. false y un mensaje en error si no se pudo leer.
bool cargarPrograma(const ProgramaDisponible& programa, std::string& texto, std::string& error);

// Dibuja el menú y espera a que se toque un programa; regresa su índice.
// desdeSD: la barra dice "SD" o "Interna".
int elegirPrograma(const std::vector<ProgramaDisponible>& programas, bool desdeSD);

// Pantalla con un error en rojo; regresa con un toque.
void mostrarError(const std::string& titulo, const std::string& mensaje);
