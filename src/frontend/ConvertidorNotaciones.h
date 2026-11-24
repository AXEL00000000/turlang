#pragma once

#include <ostream>
#include <string>
#include <vector>

#include "common/SymbolTable.h"
#include "common/Token.h"
#include "frontend/Ast.h"

// --notaciones: para cada expresión de la sección de control con al menos un
// operador binario, la conversión a posfija y a prefija con su pila de operadores,
// y la evaluación de la posfija con la pila semántica. Trabaja con los tokens del
// fuente (el rango que guarda el Parser en cada sentencia) y con los tipos de la
// tabla de símbolos; el programa ya pasó el análisis semántico.
class ConvertidorNotaciones {
public:
    ConvertidorNotaciones(const std::vector<Token>& tokens, const Programa& programa,
                          const SymbolTable& tabla);
    void imprimir(std::ostream& salida);

private:
    enum class Clase { Operando, Operador, ParIzq, ParDer };
    enum class Origen { Variable, Literal, Llamada };

    struct Simbolo {
        Clase clase;
        std::string texto;
        Origen origen = Origen::Literal;   // solo operandos
        TipoDato tipo = TipoDato::Desconocido;
    };

    const std::vector<Token>& tokens;
    const Programa& programa;
    const SymbolTable& tabla;
    int numero = 0;   // expresiones mostradas

    void recorrer(const std::vector<std::unique_ptr<Stmt>>& sentencias, std::ostream& salida);
    void imprimirExpresion(const Stmt& stmt, std::ostream& salida);
    std::vector<Simbolo> simbolos(size_t inicio, size_t fin) const;

    std::vector<Simbolo> posfija(const std::vector<Simbolo>& infija, std::ostream& salida) const;
    std::vector<Simbolo> prefija(const std::vector<Simbolo>& infija, std::ostream& salida) const;
    std::string evaluar(const std::vector<Simbolo>& posfija, std::ostream& salida) const;
};
