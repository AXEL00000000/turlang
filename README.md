# TurLang

Manual de usuario del traductor `turlang`.

## 1. Qué es TurLang

TurLang es un lenguaje para describir Máquinas de Turing deterministas de una cinta y
usarlas desde una sección de control con variables, `if`, `while` y `print`. El
traductor revisa el programa, genera código intermedio, lo optimiza y lo ejecuta en
consola; también produce ensamblador x86 y un compilado `.turc` para el prototipo
(ESP32 con pantalla táctil).

Ejemplo, `examples/sumar_uno.tur`:

```
// SumarUno: suma uno a un numero en unario
machine SumarUno {
    start q0
    accept fin
    state q0 {
        1 -> 1, R, q0
        blank -> 1, S, fin
    }
}

string entrada = "11";
if (run SumarUno(entrada, 100)) {
    print("aceptada");
} else {
    print("rechazada");
}
```

```
$ ./turlang examples/sumar_uno.tur
aceptada
```

## 2. Instalación en Windows

Para usar TurLang sin compilarlo:

1. Descarga `turlang-windows.zip` de la página de releases del repositorio (o genéralo
   con `mingw32-make paquete`, que lo deja en `dist/`).
2. Extrae el zip en cualquier carpeta.
3. Haz doble clic en `instalar.bat`. Copia `turlang.exe` a
   `%LOCALAPPDATA%\Programs\TurLang` y agrega esa carpeta al PATH del usuario, sin
   duplicarla. No necesita permisos de administrador ni toca el PATH del sistema. Si
   TurLang ya estaba instalado, lo reemplaza.
4. Abre una terminal nueva (las que ya estaban abiertas no ven el cambio) y prueba
   desde la carpeta donde extrajiste el zip:

```
turlang ejemplos\factorial.tur
```

```
factorial de 5 = 120
```

Desde ese momento `turlang` funciona en cualquier carpeta. Para desinstalarlo, haz
doble clic en `desinstalar.bat`: borra la carpeta y la quita del PATH del usuario.

| Archivo del zip | Contenido |
|---|---|
| `turlang.exe` | El traductor. |
| `instalar.bat`, `instalar.ps1` | Instalación para el usuario actual. |
| `desinstalar.bat`, `desinstalar.ps1` | Desinstalación. |
| `README.md` | Este manual. |
| `ejemplos/` | `sumar_uno.tur`, `factorial.tur`, `fibonacci.tur`, `binario.tur` y `ceros_unos.tur`. |

## 3. Requisitos

| Para | Herramienta |
|---|---|
| Compilar el traductor | g++ con C++17 y make. En Windows, MinGW (por ejemplo WinLibs) con `mingw32-make`. |
| Ensamblar el `.asm` | SASM (https://dman95.github.io/SASM/), que trae NASM y un gcc de 32 bits. |
| Correr las pruebas | PowerShell (incluido en Windows; `pwsh` en Linux o macOS). |
| Cargar el prototipo | Arduino IDE 2 con el núcleo esp32 y las bibliotecas Adafruit ILI9341 y Adafruit GFX (el táctil se lee sin biblioteca; la SD usa la del núcleo esp32). |

## 4. Compilar el traductor

```
mingw32-make          (Windows)
make                  (Linux / macOS)
```

El resultado es el ejecutable `turlang` (`turlang.exe` en Windows) en la carpeta raíz.
En VS Code, la tarea de compilación del repositorio (`.vscode/tasks.json`, Ctrl+Shift+B)
ejecuta el mismo comando. Los ejemplos de este manual se escriben como `./turlang`,
que funciona en PowerShell y en Git Bash; en `cmd` usa `.\turlang`.

## 5. Uso

```
turlang <archivo.tur> [--tokens | --arbol | --notaciones | --tabla | --cuadruplos | --costos | --asm | --esp32]
turlang <archivo.turc>
```

Sin argumentos imprime la línea de uso y termina con código 2.

| Comando | Resultado |
|---|---|
| `./turlang examples/sumar_uno.tur` | Ejecuta el programa (optimizado) en consola: `aceptada`. |
| `./turlang examples/sumar_uno.tur --tokens` | Tabla de tokens (`Línea  Col  Tipo  Lexema`) y al final `57 tokens`. |
| `./turlang examples/sumar_uno.tur --arbol` | Árbol sintáctico, un nodo por línea: `Programa`, `Maquina SumarUno (inicio: q0, acepta: fin)`, ... |
| `./turlang examples/control.tur --notaciones` | Por cada expresión con operadores: conversión a posfija y a prefija con su pila de operadores, y evaluación de la posfija con la pila semántica (tipos y temporales). |
| `./turlang examples/sumar_uno.tur --tabla` | Tabla de símbolos: Nombre, Tipo, Valor, Scope, Función, # Args, Dirección. |
| `./turlang examples/sumar_uno.tur --cuadruplos` | Cuádruplos y tripletas antes de optimizar, técnicas aplicadas y el código después de optimizar. |
| `./turlang examples/sumar_uno.tur --costos` | Ejecuta el programa y compara el original con el optimizado (tabla Medida / Antes / Después). |
| `./turlang examples/sumar_uno.tur --asm` | `generado: examples/sumar_uno.asm` (ensamblador x86 de 32 bits; no ejecuta). |
| `./turlang examples/sumar_uno.tur --esp32` | `generado: examples/sumar_uno.turc` (compilado para el prototipo; no ejecuta). |
| `./turlang examples/sumar_uno.turc` | Ejecuta el compilado (cuádruplos sin optimizar): `aceptada`. |

Salida real de `--tabla` y de `--costos` con este ejemplo:

```
$ ./turlang examples/sumar_uno.tur --tabla
Nombre    Tipo     Valor  Scope  Función  # Args  Dirección
SumarUno  machine  ---    0                       ---
q0        state    ---    1                       ---
fin       state    ---    1                       ---
entrada   string   "11"   0                       0
run       bool     ---    0      ✓        2       ---
output    string   ---    0      ✓        2       ---
repeat    string   ---    0      ✓        2       ---
input     string   ---    0      ✓        0       ---
print     void     ---    0      ✓        1       ---

$ ./turlang examples/sumar_uno.tur --costos
aceptada

Medida                                          Antes    Después
Cuádruplos de la sección de control             11       11
Cuádruplos ejecutados de la sección de control  9        9
Saltos ejecutados de la sección de control      2        2
Temporales de la sección de control             1        1
Memoria de temporales                           1 bytes  1 bytes
Cuádruplos de la máquina SumarUno               20       19
Cuádruplos ejecutados de la máquina SumarUno    37       35
```

Códigos de salida:

| Código | Significado |
|---|---|
| 0 | Todo correcto. |
| 1 | El programa tiene errores (léxicos, sintácticos o semánticos) o falló al ejecutarse. |
| 2 | Error de uso: argumentos, extensión, archivo que no se puede abrir o escribir, `.turc` dañado. |

## 6. El lenguaje

Un programa tiene cero o más máquinas y después la sección de control (al menos una
sentencia). `//` inicia un comentario hasta el final de la línea.

| Elemento | Reglas | Ejemplo |
|---|---|---|
| Máquina | `machine Nombre { start <estado> accept <estado> <estados> }`. Al menos un estado con reglas. | `machine SumarUno { start q0 accept fin state q0 { ... } }` |
| Estado | `state <nombre> { <reglas> }`, al menos una regla. El estado de aceptación no lleva bloque `state`. | `state q0 { 1 -> 1, R, q0 }` |
| Regla | `<lee> -> <escribe>, <movimiento>, <destino>`. Una regla por símbolo leído en cada estado. | `blank -> 1, S, fin` |
| Símbolo | Una letra, un dígito, `blank` (casilla vacía) o `*`. | `X`, `0`, `blank` |
| Movimiento | `R` (derecha), `L` (izquierda) o `S` (se queda). No son palabras reservadas. | `0 -> X, R, q1` |
| Comodín `*` | Al leer: cualquier símbolo sin regla propia en ese estado, excepto `blank`. Al escribir: deja el mismo símbolo. | `* -> *, L, q2` |
| Tipos | `int` (32 bits), `string`, `bool`. Toda declaración lleva valor inicial. Todas las variables son globales. | `int n = 5;` `bool ok = false;` |
| Cadenas | Entre comillas dobles; caracteres ASCII imprimibles excepto `"`; sin secuencias de escape. | `string s = "n: ";` |
| Asignación | La variable debe estar declarada y el tipo debe coincidir. | `n = n + 1;` |
| Aritméticos | `+ - * /` entre enteros; `/` es división entera. No hay menos unario (`0 - n`). | `int t = n * 2 + 1;` |
| Concatenación | `+` entre cadenas; un `int` o `bool` junto a una cadena se convierte solo. | `print("n = " + n);` |
| Relacionales | `< > <= >= == !=` entre enteros; solo en la condición de `if` o `while`, una vez y sin paréntesis propios. | `while (n <= 3) { ... }` |
| `if` / `else` | Condición bool; llaves obligatorias. | `if (ok) { print(1); } else { print(2); }` |
| `while` | Condición bool; llaves obligatorias. | `while (i < n) { i = i + 1; }` |
| `print(e)` | Imprime un int, string o bool y un salto de línea. | `print(total);` |
| `run M(cadena, límite)` | Ejecuta la máquina `M` con un máximo de pasos; regresa `true` si acepta. | `run SumarUno("11", 100)` |
| `output M(cadena, límite)` | Igual que `run`, pero regresa la cinta final sin los blancos de los extremos. | `output SumarUno("11", 100)` da `"111"` |
| `repeat(s, n)` | La cadena `s` repetida `n` veces. | `repeat("1", 5)` da `"11111"` |
| `input()` | Lee una línea del teclado (string). Asignada directo a un `int`, se convierte sola. | `int n = input();` |
| `int(s)` | Convierte una cadena a entero (admite espacios y un `-`). | `int("12") + 1` da `13` |
| `string(x)` | Convierte un int o un bool a cadena. | `string(5)` da `"5"` |

Límites al ejecutar: las cadenas y la cinta tienen a lo más 2000 caracteres; la cinta
es infinita en los dos sentidos dentro de ese límite.

## 7. Mensajes de error

Los errores del programa tienen el formato

```
archivo.tur:línea:columna: error <fase>: <mensaje>
```

El traductor no se detiene en el primer error: los muestra todos, ordenados por línea
y columna, y termina con `N errores encontrados; no se generó código.` (código 1).
Los errores de ejecución no tienen columna:

```
archivo.tur:línea: error de ejecución: <mensaje>
```

| Fase | Ejemplo real |
|---|---|
| Léxica | `errores_lexicos.tur:1:11: error léxico: carácter no reconocido '@'` |
| Sintáctica | `errores_sintacticos.tur:12:3: error sintáctico: se esperaba '=' y se encontró '+'` |
| Semántica | `regla_duplicada.tur:7:9: error semántico: regla duplicada para el símbolo 1` |
| Ejecución | `lectura.tur:2: error de ejecución: conversión inválida: "hola" no es un número` |

El último ejemplo sale de `examples/lectura.tur` con la entrada `hola`:

```
$ echo hola | ./turlang examples/lectura.tur
n: 
lectura.tur:2: error de ejecución: conversión inválida: "hola" no es un número
```

## 8. Ensamblar y ejecutar el `.asm`

`--asm` genera ensamblador NASM para x86 de 32 bits a partir del código optimizado.
Para obtener un ejecutable en Windows:

```
.\turlang examples\sumar_uno.tur --asm
scripts\ensamblar.bat examples\sumar_uno.asm
examples\sumar_uno.exe
```

```
generado: examples\sumar_uno.asm
generado: c:\...\turlang\examples\sumar_uno.exe
aceptada
```

`ensamblar.bat` busca NASM y el gcc de 32 bits en `C:\Program Files (x86)\SASM`, o en
la carpeta indicada por la variable de entorno `SASM_DIR`, y termina con un mensaje
claro si no los encuentra. El `.exe` da la misma salida y el mismo código de salida
que `turlang` con el mismo programa.

Para verlo en SASM, abre el `.asm` y revisa en la configuración de construcción que
el ensamblador sea NASM y el modo x86 (32 bits); después constrúyelo y ejecútalo
desde el menú de SASM. El archivo usa la macro `C()` para los nombres de la
biblioteca de C, de modo que también se puede ensamblar en Linux con `nasm -f elf32`.

## 9. Llevar un programa al prototipo

El prototipo es una NodeMCU ESP32 con pantalla táctil ILI9341 de 320 × 240 y ranura
microSD. Su firmware está en `esp32/turlang_esp32/`. Al encender muestra un menú con
los programas; al elegir uno lo ejecuta con la flecha en la línea actual, las
variables, la consola, la cinta de cada máquina y un teclado en pantalla para
`input()`. El Monitor serie (115200) recibe lo mismo que la consola.

| Control | Qué hace |
|---|---|
| **Vel** | Rota Paso → Lento → Normal → Rápido. Empieza en **Paso**: cada línea y cada paso de máquina esperan al botón **Sig**. |
| **Pausa** / **Seguir** | Detiene y continúa la ejecución. |
| **Salir** | Termina con `ejecución detenida`. |
| ▲ ▼ | En pausa, en modo Paso o al terminar, recorren el código. |
| **Ampliar +N** | Aparece al final de la franja de variables cuando no caben todas; muestra la lista completa hasta **Cerrar**. |
| **Repetir** / **Menu** | Al terminar el programa. |

La vista de máquina muestra el estado inicial (cinta, cabezal y estado `start`) antes
del paso 1.

### Programas en la tarjeta SD

1. Corre `mingw32-make sd` (`make sd` en Linux o macOS). Compila cada `.tur` de
   `esp32/programas/` con `--esp32` y deja los `.turc` en `dist/sd/`.
2. Copia esos `.turc` a la raíz de una microSD (FAT32) y métela en la ranura.

Al encender, si hay SD con archivos `.turc` en la raíz, el menú los lista (sin la
extensión) y la barra dice **SD**. Si no hay SD o no tiene `.turc`, usa los programas
incrustados en el firmware y la barra dice **Interna**. Si un `.turc` está dañado, el
prototipo muestra el error y regresa al menú. Un `.turc` suelto también se puede
probar en la computadora con `turlang programa.turc`.

### Programas incrustados (respaldo)

1. Pon el `.tur` en `esp32/programas/`.
2. Corre `mingw32-make esp32` (`make esp32` en Linux o macOS). Compila el traductor,
   copia `src/runtime/` a `esp32/turlang_esp32/src/runtime/`, compila cada programa
   de `esp32/programas/` con `--esp32` y genera `esp32/turlang_esp32/Programas.h`
   con todos los `.turc`. Si un programa tiene errores, se detiene y los muestra.
3. Abre `esp32/turlang_esp32/turlang_esp32.ino` en Arduino IDE 2, elige la placa
   **ESP32 Dev Module** y su puerto, y súbelo (si se queda en `Connecting...`,
   mantén presionado el botón BOOT).

`Programas.h` y `src/runtime/` del sketch se suben al repositorio, así que Arduino
IDE compila el firmware sin correr el script. Los pines y la calibración del táctil
están en `esp32/turlang_esp32/Hardware.h`: la pantalla usa el bus SPI principal, el
táctil se lee por software y la SD usa el bus HSPI. `esp32/prueba_hardware/` es la
prueba de pantalla, táctil y SD.

## 10. Pruebas

```
mingw32-make test     (Windows)
make test             (Linux / macOS, con pwsh)
```

Compila el traductor y ejecuta `scripts/probar.ps1`, que imprime una línea `OK` o
`FALLA` por prueba, al final `N pruebas, M fallas`, y termina con código 1 si alguna
falla. Junto a cada `.tur` va su salida esperada (`.esperado`) y, si hace falta, su
entrada (`.entrada`), su código de salida (`.codigo`), su código intermedio
(`.cuadruplos`) y la salida de `--notaciones` (`.notaciones`).

| Carpeta | Qué cubre |
|---|---|
| `tests/lexical` | Errores léxicos: caracteres no reconocidos y cadenas sin cerrar. |
| `tests/syntax` | Errores sintácticos y la recuperación del Parser. |
| `tests/semantic` | Variables no declaradas, tipos, reglas y estados duplicados o inexistentes, máquinas duplicadas. |
| `tests/intermediate` | Optimización (salida de `--cuadruplos`), notaciones y pila semántica (`--notaciones`) y ejecución del resultado. |
| `tests/execution` | Ejecución de programas completos, con máquinas y con entrada por teclado. |

En `tests/execution` y `tests/intermediate` cada programa se ejecuta también desde su
`.turc`, para comprobar que el código sin optimizar da la misma salida, y como código
objeto x86: se genera el `.asm`, se ensambla con `scripts\ensamblar.bat`, se ejecuta
el `.exe` y se compara con el mismo `.esperado` (prueba `<archivo> (asm)`). Si SASM no
está instalado, esas pruebas se omiten con el aviso `SASM no encontrado: se omiten las
pruebas de ensamblador`.

## 11. Demostración

```
powershell -ExecutionPolicy Bypass -File scripts/demo.ps1 [archivo.tur]
```

Recorre las fases del traductor sobre un programa (por omisión `examples/demo.tur`)
y espera Enter entre una y otra: programa fuente con números de línea, `--tokens`,
`--arbol`, `--tabla`, `--notaciones`, `--cuadruplos`, `--costos`, las primeras 60
líneas del `.asm` y, por último, ensambla y ejecuta el `.exe` (necesita SASM) junto a
la salida del intérprete para compararlas. Al terminar borra el `.asm`, el `.obj` y el
`.exe`.

## 12. Estructura del repositorio

```
src/main.cpp        línea de comandos
src/common/         tokens, errores, tabla de símbolos, tablas de texto, entrada y salida de consola
src/frontend/       Lexer, árbol sintáctico, Parser, análisis semántico y notaciones
src/ir/             código intermedio, tripletas, optimizador, costos e impresión
src/backend/        generador de ensamblador x86
src/runtime/        cuádruplos, intérprete, simulador de máquinas y .turc (también para el ESP32)
scripts/            ensamblar.bat (NASM + gcc de 32 bits), probar.ps1 (pruebas),
                    demo.ps1 (demostración), instalar y desinstalar (.bat y .ps1),
                    paquete.ps1 (arma el zip), sincronizar_esp32.ps1 (prepara el
                    firmware) y generar_sd.ps1 (los .turc para la SD)
dist/               turlang-windows.zip (mingw32-make paquete) y sd/ (mingw32-make sd);
                    no se sube
tests/              pruebas automáticas por fase
examples/           programas .tur de ejemplo
esp32/turlang_esp32/  firmware del prototipo (sketch de Arduino)
esp32/programas/    programas .tur del prototipo (incrustados y para la SD)
esp32/prueba_hardware/  prueba de pantalla, táctil y SD
```
