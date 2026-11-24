#include "frontend/ConvertidorNotaciones.h"

#include <algorithm>

#include "common/Tabla.h"

namespace {

bool esOperador(TipoToken t) {
    switch (t) {
        case TipoToken::Mas: case TipoToken::Menos: case TipoToken::Por: case TipoToken::Entre:
        case TipoToken::Menor: case TipoToken::Mayor: case TipoToken::MenorIgual:
        case TipoToken::MayorIgual: case TipoToken::Igual: case TipoToken::Distinto:
            return true;
        default:
            return false;
    }
}

bool esRelacional(const std::string& op) {
    return op == "<" || op == ">" || op == "<=" || op == ">=" || op == "==" || op == "!=";
}

// * / = 3; + - = 2; relacionales = 1.
int precedencia(const std::string& op) {
    if (op == "*" || op == "/") return 3;
    if (op == "+" || op == "-") return 2;
    return 1;
}

// Texto de un token tal como aparece en el fuente.
std::string textoToken(const Token& t) {
    return t.tipo == TipoToken::Str ? "\"" + t.lexema + "\"" : t.lexema;
}

// Une los tokens de una llamada o de una expresión: sin espacio después de '(' ni
// antes de ')' o ','; sin espacio entre el nombre de una función y su '('.
std::string unir(const std::vector<Token>& tokens, size_t inicio, size_t fin) {
    std::string texto;
    for (size_t i = inicio; i < fin; ++i) {
        const Token& t = tokens[i];
        if (i > inicio) {
            TipoToken anterior = tokens[i - 1].tipo;
            bool sinEspacio = anterior == TipoToken::ParIzq || t.tipo == TipoToken::ParDer ||
                              t.tipo == TipoToken::Coma;
            if (t.tipo == TipoToken::ParIzq &&
                (anterior == TipoToken::Id || anterior == TipoToken::Repeat ||
                 anterior == TipoToken::Input || anterior == TipoToken::Int ||
                 anterior == TipoToken::String)) {
                sinEspacio = true;
            }
            if (!sinEspacio) texto += ' ';
        }
        texto += textoToken(t);
    }
    return texto;
}

TipoDato tipoLlamada(TipoToken t) {
    switch (t) {
        case TipoToken::Run: return TipoDato::Bool;
        case TipoToken::Int: return TipoDato::Int;
        default:             return TipoDato::String;   // output, repeat, input, string()
    }
}

}  // namespace

ConvertidorNotaciones::ConvertidorNotaciones(const std::vector<Token>& tokens,
                                             const Programa& programa, const SymbolTable& tabla)
    : tokens(tokens), programa(programa), tabla(tabla) {}

void ConvertidorNotaciones::imprimir(std::ostream& salida) {
    numero = 0;
    recorrer(programa.sentencias, salida);
}

// En orden de aparición: la expresión de la sentencia y después sus bloques.
void ConvertidorNotaciones::recorrer(const std::vector<std::unique_ptr<Stmt>>& sentencias,
                                     std::ostream& salida) {
    for (const auto& stmt : sentencias) {
        if (stmt->expr) imprimirExpresion(*stmt, salida);
        recorrer(stmt->cuerpo, salida);
        recorrer(stmt->cuerpoElse, salida);
    }
}

// Operandos (una llamada completa es un solo operando), operadores y paréntesis.
std::vector<ConvertidorNotaciones::Simbolo> ConvertidorNotaciones::simbolos(size_t inicio,
                                                                            size_t fin) const {
    std::vector<Simbolo> lista;
    size_t i = inicio;
    while (i < fin) {
        const Token& t = tokens[i];
        Simbolo s{Clase::Operando, textoToken(t)};
        switch (t.tipo) {
            case TipoToken::ParIzq: s.clase = Clase::ParIzq; break;
            case TipoToken::ParDer: s.clase = Clase::ParDer; break;
            case TipoToken::Id: {
                s.origen = Origen::Variable;
                const ::Simbolo* variable = tabla.buscar(t.lexema);
                s.tipo = variable != nullptr ? variable->tipo : TipoDato::Desconocido;
                break;
            }
            case TipoToken::Num:   s.tipo = TipoDato::Int; break;
            case TipoToken::Str:   s.tipo = TipoDato::String; break;
            case TipoToken::True:
            case TipoToken::False: s.tipo = TipoDato::Bool; break;
            case TipoToken::Run: case TipoToken::Output: case TipoToken::Repeat:
            case TipoToken::Input: case TipoToken::Int: case TipoToken::String: {
                // Hasta el ')' que cierra la llamada.
                size_t j = i + 1;
                while (j < fin && tokens[j].tipo != TipoToken::ParIzq) ++j;
                int profundidad = 0;
                for (; j < fin; ++j) {
                    if (tokens[j].tipo == TipoToken::ParIzq) ++profundidad;
                    if (tokens[j].tipo == TipoToken::ParDer && --profundidad == 0) break;
                }
                size_t ultimo = std::min(j + 1, fin);
                s.origen = Origen::Llamada;
                s.tipo = tipoLlamada(t.tipo);
                s.texto = unir(tokens, i, ultimo);
                lista.push_back(s);
                i = ultimo;
                continue;
            }
            default:
                if (esOperador(t.tipo)) s.clase = Clase::Operador;
                break;
        }
        lista.push_back(s);
        ++i;
    }
    return lista;
}

namespace {

std::string textoPila(const std::vector<std::string>& pila) {
    if (pila.empty()) return "(vacía)";
    std::string texto;
    for (const std::string& s : pila) {
        if (!texto.empty()) texto += ' ';
        texto += s;
    }
    return texto;
}

}  // namespace

void ConvertidorNotaciones::imprimirExpresion(const Stmt& stmt, std::ostream& salida) {
    std::vector<Simbolo> infija = simbolos(stmt.primerToken, stmt.finToken);
    bool conOperador = std::any_of(infija.begin(), infija.end(),
                                   [](const Simbolo& s) { return s.clase == Clase::Operador; });
    if (!conOperador) return;

    ++numero;
    if (numero > 1) salida << '\n';
    salida << "Expresión " << numero << " (línea " << tokens[stmt.primerToken].linea
           << "): " << unir(tokens, stmt.primerToken, stmt.finToken) << "\n\n";

    std::vector<Simbolo> post = posfija(infija, salida);
    salida << '\n';
    prefija(infija, salida);
    salida << '\n';
    std::string resultado = evaluar(post, salida);
    salida << "Resultado: " << resultado << '\n';
}

// De izquierda a derecha; un operador desapila los de igual o mayor precedencia.
std::vector<ConvertidorNotaciones::Simbolo> ConvertidorNotaciones::posfija(
    const std::vector<Simbolo>& infija, std::ostream& salida) const {
    std::vector<std::vector<std::string>> filas = {
        {"Paso", "Símbolo leído", "Pila de operadores", "Salida"}};
    std::vector<Simbolo> pila;
    std::vector<Simbolo> resultado;

    auto fila = [&](const std::string& leido) {
        std::vector<std::string> textosPila, textosSalida;
        for (const Simbolo& s : pila) textosPila.push_back(s.texto);
        for (const Simbolo& s : resultado) textosSalida.push_back(s.texto);
        filas.push_back({std::to_string(filas.size()), leido, textoPila(textosPila),
                         textoPila(textosSalida) == "(vacía)" ? "" : textoPila(textosSalida)});
    };

    for (const Simbolo& s : infija) {
        switch (s.clase) {
            case Clase::Operando:
                resultado.push_back(s);
                break;
            case Clase::ParIzq:
                pila.push_back(s);
                break;
            case Clase::ParDer:
                while (!pila.empty() && pila.back().clase != Clase::ParIzq) {
                    resultado.push_back(pila.back());
                    pila.pop_back();
                }
                if (!pila.empty()) pila.pop_back();
                break;
            case Clase::Operador:
                while (!pila.empty() && pila.back().clase == Clase::Operador &&
                       precedencia(pila.back().texto) >= precedencia(s.texto)) {
                    resultado.push_back(pila.back());
                    pila.pop_back();
                }
                pila.push_back(s);
                break;
        }
        fila(s.texto);
    }
    while (!pila.empty()) {
        if (pila.back().clase == Clase::Operador) resultado.push_back(pila.back());
        pila.pop_back();
    }
    fila("fin");

    salida << "Conversión a posfija\n";
    imprimirTabla(filas, salida);
    std::vector<std::string> textos;
    for (const Simbolo& s : resultado) textos.push_back(s.texto);
    salida << "Posfija: " << textoPila(textos) << '\n';
    return resultado;
}

// De derecha a izquierda (los paréntesis se intercambian); un operador desapila solo
// los de precedencia estrictamente mayor; al final se invierte la salida.
std::vector<ConvertidorNotaciones::Simbolo> ConvertidorNotaciones::prefija(
    const std::vector<Simbolo>& infija, std::ostream& salida) const {
    std::vector<std::vector<std::string>> filas = {
        {"Paso", "Símbolo leído", "Pila de operadores", "Salida"}};
    std::vector<Simbolo> pila;
    std::vector<Simbolo> resultado;

    auto fila = [&](const std::string& leido) {
        std::vector<std::string> textosPila, textosSalida;
        for (const Simbolo& s : pila) textosPila.push_back(s.texto);
        for (const Simbolo& s : resultado) textosSalida.push_back(s.texto);
        filas.push_back({std::to_string(filas.size()), leido, textoPila(textosPila),
                         textoPila(textosSalida) == "(vacía)" ? "" : textoPila(textosSalida)});
    };

    for (auto it = infija.rbegin(); it != infija.rend(); ++it) {
        const Simbolo& s = *it;
        switch (s.clase) {
            case Clase::Operando:
                resultado.push_back(s);
                break;
            case Clase::ParDer:   // al recorrer al revés, ')' abre
                pila.push_back(s);
                break;
            case Clase::ParIzq:   // y '(' cierra
                while (!pila.empty() && pila.back().clase != Clase::ParDer) {
                    resultado.push_back(pila.back());
                    pila.pop_back();
                }
                if (!pila.empty()) pila.pop_back();
                break;
            case Clase::Operador:
                while (!pila.empty() && pila.back().clase == Clase::Operador &&
                       precedencia(pila.back().texto) > precedencia(s.texto)) {
                    resultado.push_back(pila.back());
                    pila.pop_back();
                }
                pila.push_back(s);
                break;
        }
        fila(s.texto);
    }
    while (!pila.empty()) {
        if (pila.back().clase == Clase::Operador) resultado.push_back(pila.back());
        pila.pop_back();
    }
    fila("fin");
    std::reverse(resultado.begin(), resultado.end());

    salida << "Conversión a prefija (de derecha a izquierda; al final se invierte la salida)\n";
    imprimirTabla(filas, salida);
    std::vector<std::string> textos;
    for (const Simbolo& s : resultado) textos.push_back(s.texto);
    salida << "Prefija: " << textoPila(textos) << '\n';
    return resultado;
}

// Recorre la posfija con la pila semántica: cada operador desapila dos operandos,
// verifica sus tipos con las reglas del SemanticAnalyzer y apila un temporal.
std::string ConvertidorNotaciones::evaluar(const std::vector<Simbolo>& posfija,
                                           std::ostream& salida) const {
    struct Entrada {
        std::string texto;
        TipoDato tipo;
        std::string mostrar() const { return texto + ":" + nombreTipoDato(tipo); }
    };
    std::vector<std::vector<std::string>> filas = {{"Paso", "Símbolo", "Acción", "Pila semántica"}};
    std::vector<Entrada> pila;
    int temporales = 0;

    for (const Simbolo& s : posfija) {
        std::string accion;
        if (s.clase == Clase::Operando) {
            pila.push_back({s.texto, s.tipo});
            accion = s.origen == Origen::Variable ? "Se busca " + s.texto +
                                                        " en la tabla de símbolos y se apila con su tipo."
                   : s.origen == Origen::Llamada  ? "Se apila el resultado de la llamada con su tipo."
                                                  : "Se apila la constante con su tipo.";
        } else {
            Entrada der = pila.empty() ? Entrada{"?", TipoDato::Desconocido} : pila.back();
            if (!pila.empty()) pila.pop_back();
            Entrada izq = pila.empty() ? Entrada{"?", TipoDato::Desconocido} : pila.back();
            if (!pila.empty()) pila.pop_back();

            TipoDato tipo = TipoDato::Desconocido;
            std::string conversion;
            const std::string& op = s.texto;
            if (izq.tipo == TipoDato::Int && der.tipo == TipoDato::Int) {
                tipo = esRelacional(op) ? TipoDato::Bool : TipoDato::Int;
            } else if (op == "+" && izq.tipo == TipoDato::String && der.tipo == TipoDato::String) {
                tipo = TipoDato::String;
            } else if (op == "+" && izq.tipo == TipoDato::String &&
                       (der.tipo == TipoDato::Int || der.tipo == TipoDato::Bool)) {
                tipo = TipoDato::String;
                conversion = der.tipo == TipoDato::Int ? "int" : "bool";
            } else if (op == "+" && der.tipo == TipoDato::String &&
                       (izq.tipo == TipoDato::Int || izq.tipo == TipoDato::Bool)) {
                tipo = TipoDato::String;
                conversion = izq.tipo == TipoDato::Int ? "int" : "bool";
            }
            accion = std::string("Se desapilan dos operandos, se verifica ") +
                     nombreTipoDato(izq.tipo) + " " + op + " " + nombreTipoDato(der.tipo) +
                     " y se apila el temporal.";
            if (!conversion.empty()) accion += " " + conversion + " se convierte a string.";
            pila.push_back({"T" + std::to_string(++temporales), tipo});
        }
        std::string textoPilaSem = "[";
        for (size_t i = 0; i < pila.size(); ++i) {
            if (i > 0) textoPilaSem += ", ";
            textoPilaSem += pila[i].mostrar();
        }
        textoPilaSem += "]";
        filas.push_back({std::to_string(filas.size()), s.texto, accion, textoPilaSem});
    }

    salida << "Evaluación con la pila semántica\n";
    imprimirTabla(filas, salida);
    return pila.empty() ? "?" : pila.back().mostrar();
}
