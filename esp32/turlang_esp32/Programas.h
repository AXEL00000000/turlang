#pragma once

// GENERADO por scripts/sincronizar_esp32.ps1 (mingw32-make esp32). No editar a mano:
// los programas salen de esp32/programas/.

struct ProgramaIncrustado { const char* nombre; const char* turc; };

inline const ProgramaIncrustado PROGRAMAS[] = {
    {"binario", R"TURC(TURC	1
NOMBRE	binario.tur
FUENTE	19
machine Incrementar {
    start derecha
    accept fin
    state derecha {
        0 -> 0, R, derecha
        1 -> 1, R, derecha
        blank -> blank, L, suma
    }
    state suma {
        1 -> 0, L, suma
        0 -> 1, S, fin
        blank -> 1, S, fin
    }
}

print(output Incrementar("1011", 100));
print(output Incrementar("111", 100));
print(output Incrementar("0", 100));
print(run Incrementar("12", 100));
VARS	0
MAQUINAS	1
MAQUINA	Incrementar	47
=	1	Vcadena	-	K
=	1	E0	-	Vcabezal
=	1	E0	-	Vpasos
=	1	Vmaximo	-	Vlimite
<	4	Vpasos	Vlimite	T1
if-false	4	T1	-	J47
+	4	Vpasos	E1	T2
=	4	T2	-	Vpasos
=[]	4	K	Vcabezal	T3
==	5	T3	S0	T4
if-false	5	T4	-	J16
[]=	5	S0	Vcabezal	K
+	5	Vcabezal	E1	T5
=	5	T5	-	Vcabezal
jump	5	-	-	J5
==	6	T3	S1	T6
if-false	6	T6	-	J22
[]=	6	S1	Vcabezal	K
+	6	Vcabezal	E1	T7
=	6	T7	-	Vcabezal
jump	6	-	-	J5
==	7	T3	Sblank	T8
if-false	7	T8	-	J47
[]=	7	Sblank	Vcabezal	K
-	7	Vcabezal	E1	T9
=	7	T9	-	Vcabezal
jump	7	-	-	J28
<	9	Vpasos	Vlimite	T10
if-false	9	T10	-	J47
+	9	Vpasos	E1	T11
=	9	T11	-	Vpasos
=[]	9	K	Vcabezal	T12
==	10	T12	S1	T13
if-false	10	T13	-	J39
[]=	10	S0	Vcabezal	K
-	10	Vcabezal	E1	T14
=	10	T14	-	Vcabezal
jump	10	-	-	J28
==	11	T12	S0	T15
if-false	11	T15	-	J43
[]=	11	S1	Vcabezal	K
ret	11	Btrue	-	-
==	12	T12	Sblank	T16
if-false	12	T16	-	J47
[]=	12	S1	Vcabezal	K
ret	12	Btrue	-	-
ret	1	Bfalse	-	-
PRINCIPAL	24
param	16	C1011	-	-
param	16	E100	-	-
call	16	FIncrementar	E2	T1
=	16	K	-	T2
param	16	T2	-	-
call	16	Fprint	E1	-
param	17	C111	-	-
param	17	E100	-	-
call	17	FIncrementar	E2	T3
=	17	K	-	T4
param	17	T4	-	-
call	17	Fprint	E1	-
param	18	C0	-	-
param	18	E100	-	-
call	18	FIncrementar	E2	T5
=	18	K	-	T6
param	18	T6	-	-
call	18	Fprint	E1	-
param	19	C12	-	-
param	19	E100	-	-
call	19	FIncrementar	E2	T7
param	19	T7	-	-
call	19	Fprint	E1	-
ret	0	-	-	-
FIN
)TURC"},
    {"binario_teclado", R"TURC(TURC	1
NOMBRE	binario_teclado.tur
FUENTE	38
// Pide un numero binario, lo valida con una maquina y le suma uno con otra
machine EsBinario {
    start q0
    accept fin
    state q0 {
        0 -> 0, R, q1
        1 -> 1, R, q1
    }
    state q1 {
        0 -> 0, R, q1
        1 -> 1, R, q1
        blank -> blank, S, fin
    }
}

machine Incrementar {
    start derecha
    accept fin
    state derecha {
        0 -> 0, R, derecha
        1 -> 1, R, derecha
        blank -> blank, L, suma
    }
    state suma {
        1 -> 0, L, suma
        0 -> 1, S, fin
        blank -> 1, S, fin
    }
}

print("Escribe un numero binario:");
string b = input();
if (run EsBinario(b, 200)) {
    string r = output Incrementar(b, 200);
    print(b + " + 1 = " + r);
} else {
    print("No es un numero binario");
}
VARS	2
b	string
r	string
MAQUINAS	2
MAQUINA	EsBinario	43
=	2	Vcadena	-	K
=	2	E0	-	Vcabezal
=	2	E0	-	Vpasos
=	2	Vmaximo	-	Vlimite
<	5	Vpasos	Vlimite	T1
if-false	5	T1	-	J43
+	5	Vpasos	E1	T2
=	5	T2	-	Vpasos
=[]	5	K	Vcabezal	T3
==	6	T3	S0	T4
if-false	6	T4	-	J16
[]=	6	S0	Vcabezal	K
+	6	Vcabezal	E1	T5
=	6	T5	-	Vcabezal
jump	6	-	-	J22
==	7	T3	S1	T6
if-false	7	T6	-	J43
[]=	7	S1	Vcabezal	K
+	7	Vcabezal	E1	T7
=	7	T7	-	Vcabezal
jump	7	-	-	J22
<	9	Vpasos	Vlimite	T8
if-false	9	T8	-	J43
+	9	Vpasos	E1	T9
=	9	T9	-	Vpasos
=[]	9	K	Vcabezal	T10
==	10	T10	S0	T11
if-false	10	T11	-	J33
[]=	10	S0	Vcabezal	K
+	10	Vcabezal	E1	T12
=	10	T12	-	Vcabezal
jump	10	-	-	J22
==	11	T10	S1	T13
if-false	11	T13	-	J39
[]=	11	S1	Vcabezal	K
+	11	Vcabezal	E1	T14
=	11	T14	-	Vcabezal
jump	11	-	-	J22
==	12	T10	Sblank	T15
if-false	12	T15	-	J43
[]=	12	Sblank	Vcabezal	K
ret	12	Btrue	-	-
ret	2	Bfalse	-	-
MAQUINA	Incrementar	47
=	16	Vcadena	-	K
=	16	E0	-	Vcabezal
=	16	E0	-	Vpasos
=	16	Vmaximo	-	Vlimite
<	19	Vpasos	Vlimite	T1
if-false	19	T1	-	J47
+	19	Vpasos	E1	T2
=	19	T2	-	Vpasos
=[]	19	K	Vcabezal	T3
==	20	T3	S0	T4
if-false	20	T4	-	J16
[]=	20	S0	Vcabezal	K
+	20	Vcabezal	E1	T5
=	20	T5	-	Vcabezal
jump	20	-	-	J5
==	21	T3	S1	T6
if-false	21	T6	-	J22
[]=	21	S1	Vcabezal	K
+	21	Vcabezal	E1	T7
=	21	T7	-	Vcabezal
jump	21	-	-	J5
==	22	T3	Sblank	T8
if-false	22	T8	-	J47
[]=	22	Sblank	Vcabezal	K
-	22	Vcabezal	E1	T9
=	22	T9	-	Vcabezal
jump	22	-	-	J28
<	24	Vpasos	Vlimite	T10
if-false	24	T10	-	J47
+	24	Vpasos	E1	T11
=	24	T11	-	Vpasos
=[]	24	K	Vcabezal	T12
==	25	T12	S1	T13
if-false	25	T13	-	J39
[]=	25	S0	Vcabezal	K
-	25	Vcabezal	E1	T14
=	25	T14	-	Vcabezal
jump	25	-	-	J28
==	26	T12	S0	T15
if-false	26	T15	-	J43
[]=	26	S1	Vcabezal	K
ret	26	Btrue	-	-
==	27	T12	Sblank	T16
if-false	27	T16	-	J47
[]=	27	S1	Vcabezal	K
ret	27	Btrue	-	-
ret	16	Bfalse	-	-
PRINCIPAL	21
param	31	CEscribe un numero binario:	-	-
call	31	Fprint	E1	-
call	32	Finput	E0	T1
=	32	T1	-	Vb
param	33	Vb	-	-
param	33	E200	-	-
call	33	FEsBinario	E2	T2
if-false	33	T2	-	J19
param	34	Vb	-	-
param	34	E200	-	-
call	34	FIncrementar	E2	T3
=	34	K	-	T4
=	34	T4	-	Vr
+	35	Vb	C + 1 = 	T5
+	35	T5	Vr	T6
param	35	T6	-	-
call	35	Fprint	E1	-
jump	33	-	-	J21
param	37	CNo es un numero binario	-	-
call	37	Fprint	E1	-
ret	0	-	-	-
FIN
)TURC"},
    {"ceros_unos", R"TURC(TURC	1
NOMBRE	ceros_unos.tur
FUENTE	31
machine CerosUnos {
    start q0
    accept fin
    state q0 {
        0 -> X, R, q1
        Y -> Y, R, q3
    }
    state q1 {
        0 -> 0, R, q1
        Y -> Y, R, q1
        1 -> Y, L, q2
    }
    state q2 {
        X -> X, R, q0
        * -> *, L, q2
    }
    state q3 {
        Y -> Y, R, q3
        blank -> blank, S, fin
    }
}

print(run CerosUnos("01", 100));
print(run CerosUnos("0011", 100));
print(run CerosUnos("000111", 100));
print(run CerosUnos("001", 100));
print(run CerosUnos("011", 100));
print(run CerosUnos("10", 100));
print(run CerosUnos("", 100));
print(run CerosUnos("000111", 20));
print(output CerosUnos("0011", 100));
VARS	0
MAQUINAS	1
MAQUINA	CerosUnos	76
=	1	Vcadena	-	K
=	1	E0	-	Vcabezal
=	1	E0	-	Vpasos
=	1	Vmaximo	-	Vlimite
<	4	Vpasos	Vlimite	T1
if-false	4	T1	-	J76
+	4	Vpasos	E1	T2
=	4	T2	-	Vpasos
=[]	4	K	Vcabezal	T3
==	5	T3	S0	T4
if-false	5	T4	-	J16
[]=	5	SX	Vcabezal	K
+	5	Vcabezal	E1	T5
=	5	T5	-	Vcabezal
jump	5	-	-	J22
==	6	T3	SY	T6
if-false	6	T6	-	J76
[]=	6	SY	Vcabezal	K
+	6	Vcabezal	E1	T7
=	6	T7	-	Vcabezal
jump	6	-	-	J61
<	8	Vpasos	Vlimite	T8
if-false	8	T8	-	J76
+	8	Vpasos	E1	T9
=	8	T9	-	Vpasos
=[]	8	K	Vcabezal	T10
==	9	T10	S0	T11
if-false	9	T11	-	J33
[]=	9	S0	Vcabezal	K
+	9	Vcabezal	E1	T12
=	9	T12	-	Vcabezal
jump	9	-	-	J22
==	10	T10	SY	T13
if-false	10	T13	-	J39
[]=	10	SY	Vcabezal	K
+	10	Vcabezal	E1	T14
=	10	T14	-	Vcabezal
jump	10	-	-	J22
==	11	T10	S1	T15
if-false	11	T15	-	J76
[]=	11	SY	Vcabezal	K
-	11	Vcabezal	E1	T16
=	11	T16	-	Vcabezal
jump	11	-	-	J45
<	13	Vpasos	Vlimite	T17
if-false	13	T17	-	J76
+	13	Vpasos	E1	T18
=	13	T18	-	Vpasos
=[]	13	K	Vcabezal	T19
==	14	T19	SX	T20
if-false	14	T20	-	J56
[]=	14	SX	Vcabezal	K
+	14	Vcabezal	E1	T21
=	14	T21	-	Vcabezal
jump	14	-	-	J5
!=	15	T19	Sblank	T22
if-false	15	T22	-	J76
-	15	Vcabezal	E1	T23
=	15	T23	-	Vcabezal
jump	15	-	-	J45
<	17	Vpasos	Vlimite	T24
if-false	17	T24	-	J76
+	17	Vpasos	E1	T25
=	17	T25	-	Vpasos
=[]	17	K	Vcabezal	T26
==	18	T26	SY	T27
if-false	18	T27	-	J72
[]=	18	SY	Vcabezal	K
+	18	Vcabezal	E1	T28
=	18	T28	-	Vcabezal
jump	18	-	-	J61
==	19	T26	Sblank	T29
if-false	19	T29	-	J76
[]=	19	Sblank	Vcabezal	K
ret	19	Btrue	-	-
ret	1	Bfalse	-	-
PRINCIPAL	47
param	23	C01	-	-
param	23	E100	-	-
call	23	FCerosUnos	E2	T1
param	23	T1	-	-
call	23	Fprint	E1	-
param	24	C0011	-	-
param	24	E100	-	-
call	24	FCerosUnos	E2	T2
param	24	T2	-	-
call	24	Fprint	E1	-
param	25	C000111	-	-
param	25	E100	-	-
call	25	FCerosUnos	E2	T3
param	25	T3	-	-
call	25	Fprint	E1	-
param	26	C001	-	-
param	26	E100	-	-
call	26	FCerosUnos	E2	T4
param	26	T4	-	-
call	26	Fprint	E1	-
param	27	C011	-	-
param	27	E100	-	-
call	27	FCerosUnos	E2	T5
param	27	T5	-	-
call	27	Fprint	E1	-
param	28	C10	-	-
param	28	E100	-	-
call	28	FCerosUnos	E2	T6
param	28	T6	-	-
call	28	Fprint	E1	-
param	29	C	-	-
param	29	E100	-	-
call	29	FCerosUnos	E2	T7
param	29	T7	-	-
call	29	Fprint	E1	-
param	30	C000111	-	-
param	30	E20	-	-
call	30	FCerosUnos	E2	T8
param	30	T8	-	-
call	30	Fprint	E1	-
param	31	C0011	-	-
param	31	E100	-	-
call	31	FCerosUnos	E2	T9
=	31	K	-	T10
param	31	T10	-	-
call	31	Fprint	E1	-
ret	0	-	-	-
FIN
)TURC"},
    {"cifrado", R"TURC(TURC	1
NOMBRE	cifrado.tur
FUENTE	175
// Cifrado Cesar sobre las letras a-z: cifra un mensaje, lo descifra y
// comprueba que se recupera el original
machine Cifrar {
    start q0
    accept fin
    state q0 {
        a -> b, R, q0
        b -> c, R, q0
        c -> d, R, q0
        d -> e, R, q0
        e -> f, R, q0
        f -> g, R, q0
        g -> h, R, q0
        h -> i, R, q0
        i -> j, R, q0
        j -> k, R, q0
        k -> l, R, q0
        l -> m, R, q0
        m -> n, R, q0
        n -> o, R, q0
        o -> p, R, q0
        p -> q, R, q0
        q -> r, R, q0
        r -> s, R, q0
        s -> t, R, q0
        t -> u, R, q0
        u -> v, R, q0
        v -> w, R, q0
        w -> x, R, q0
        x -> y, R, q0
        y -> z, R, q0
        z -> a, R, q0
        blank -> blank, S, fin
    }
}

machine Descifrar {
    start q0
    accept fin
    state q0 {
        a -> z, R, q0
        b -> a, R, q0
        c -> b, R, q0
        d -> c, R, q0
        e -> d, R, q0
        f -> e, R, q0
        g -> f, R, q0
        h -> g, R, q0
        i -> h, R, q0
        j -> i, R, q0
        k -> j, R, q0
        l -> k, R, q0
        m -> l, R, q0
        n -> m, R, q0
        o -> n, R, q0
        p -> o, R, q0
        q -> p, R, q0
        r -> q, R, q0
        s -> r, R, q0
        t -> s, R, q0
        u -> t, R, q0
        v -> u, R, q0
        w -> v, R, q0
        x -> w, R, q0
        y -> x, R, q0
        z -> y, R, q0
        blank -> blank, S, fin
    }
}

// Acepta "x0y" si x y y son iguales. Marca con X cada letra de x, la lleva
// en el estado hasta y, y la tacha ahi. Solo para las letras de "turlang".
machine Comparar {
    start inicio
    accept iguales
    state inicio {
        X -> X, R, inicio
        t -> X, R, llevaT
        u -> X, R, llevaU
        r -> X, R, llevaR
        l -> X, R, llevaL
        a -> X, R, llevaA
        n -> X, R, llevaN
        g -> X, R, llevaG
        0 -> 0, R, resto
    }
    state llevaT {
        0 -> 0, R, buscaT
        * -> *, R, llevaT
    }
    state buscaT {
        X -> X, R, buscaT
        t -> X, L, regresa
    }
    state llevaU {
        0 -> 0, R, buscaU
        * -> *, R, llevaU
    }
    state buscaU {
        X -> X, R, buscaU
        u -> X, L, regresa
    }
    state llevaR {
        0 -> 0, R, buscaR
        * -> *, R, llevaR
    }
    state buscaR {
        X -> X, R, buscaR
        r -> X, L, regresa
    }
    state llevaL {
        0 -> 0, R, buscaL
        * -> *, R, llevaL
    }
    state buscaL {
        X -> X, R, buscaL
        l -> X, L, regresa
    }
    state llevaA {
        0 -> 0, R, buscaA
        * -> *, R, llevaA
    }
    state buscaA {
        X -> X, R, buscaA
        a -> X, L, regresa
    }
    state llevaN {
        0 -> 0, R, buscaN
        * -> *, R, llevaN
    }
    state buscaN {
        X -> X, R, buscaN
        n -> X, L, regresa
    }
    state llevaG {
        0 -> 0, R, buscaG
        * -> *, R, llevaG
    }
    state buscaG {
        X -> X, R, buscaG
        g -> X, L, regresa
    }
    state regresa {
        * -> *, L, regresa
        blank -> blank, R, inicio
    }
    state resto {
        X -> X, R, resto
        blank -> blank, S, iguales
    }
}

string mensaje = "turlang";
int vueltas = 1;      // posiciones que avanza cada letra
int limite = 500;     // pasos maximos de cada maquina
string cifrado = mensaje;
int i = 0;
while (i < vueltas) {
    cifrado = output Cifrar(cifrado, limite);
    i = i + 1;
}
print("Cifrado: " + cifrado);
string descifrado = cifrado;
i = 0;
while (i < vueltas) {
    descifrado = output Descifrar(descifrado, limite);
    i = i + 1;
}
print("Descifrado: " + descifrado);
bool correcto = run Comparar(mensaje + "0" + descifrado, limite);
if (correcto) {
    print("Coincide con el original");
} else {
    print("No coincide con el original");
}
VARS	7
mensaje	string
vueltas	int
limite	int
cifrado	string
i	int
descifrado	string
correcto	bool
MAQUINAS	3
MAQUINA	Cifrar	170
=	3	Vcadena	-	K
=	3	E0	-	Vcabezal
=	3	E0	-	Vpasos
=	3	Vmaximo	-	Vlimite
<	6	Vpasos	Vlimite	T1
if-false	6	T1	-	J170
+	6	Vpasos	E1	T2
=	6	T2	-	Vpasos
=[]	6	K	Vcabezal	T3
==	7	T3	Sa	T4
if-false	7	T4	-	J16
[]=	7	Sb	Vcabezal	K
+	7	Vcabezal	E1	T5
=	7	T5	-	Vcabezal
jump	7	-	-	J5
==	8	T3	Sb	T6
if-false	8	T6	-	J22
[]=	8	Sc	Vcabezal	K
+	8	Vcabezal	E1	T7
=	8	T7	-	Vcabezal
jump	8	-	-	J5
==	9	T3	Sc	T8
if-false	9	T8	-	J28
[]=	9	Sd	Vcabezal	K
+	9	Vcabezal	E1	T9
=	9	T9	-	Vcabezal
jump	9	-	-	J5
==	10	T3	Sd	T10
if-false	10	T10	-	J34
[]=	10	Se	Vcabezal	K
+	10	Vcabezal	E1	T11
=	10	T11	-	Vcabezal
jump	10	-	-	J5
==	11	T3	Se	T12
if-false	11	T12	-	J40
[]=	11	Sf	Vcabezal	K
+	11	Vcabezal	E1	T13
=	11	T13	-	Vcabezal
jump	11	-	-	J5
==	12	T3	Sf	T14
if-false	12	T14	-	J46
[]=	12	Sg	Vcabezal	K
+	12	Vcabezal	E1	T15
=	12	T15	-	Vcabezal
jump	12	-	-	J5
==	13	T3	Sg	T16
if-false	13	T16	-	J52
[]=	13	Sh	Vcabezal	K
+	13	Vcabezal	E1	T17
=	13	T17	-	Vcabezal
jump	13	-	-	J5
==	14	T3	Sh	T18
if-false	14	T18	-	J58
[]=	14	Si	Vcabezal	K
+	14	Vcabezal	E1	T19
=	14	T19	-	Vcabezal
jump	14	-	-	J5
==	15	T3	Si	T20
if-false	15	T20	-	J64
[]=	15	Sj	Vcabezal	K
+	15	Vcabezal	E1	T21
=	15	T21	-	Vcabezal
jump	15	-	-	J5
==	16	T3	Sj	T22
if-false	16	T22	-	J70
[]=	16	Sk	Vcabezal	K
+	16	Vcabezal	E1	T23
=	16	T23	-	Vcabezal
jump	16	-	-	J5
==	17	T3	Sk	T24
if-false	17	T24	-	J76
[]=	17	Sl	Vcabezal	K
+	17	Vcabezal	E1	T25
=	17	T25	-	Vcabezal
jump	17	-	-	J5
==	18	T3	Sl	T26
if-false	18	T26	-	J82
[]=	18	Sm	Vcabezal	K
+	18	Vcabezal	E1	T27
=	18	T27	-	Vcabezal
jump	18	-	-	J5
==	19	T3	Sm	T28
if-false	19	T28	-	J88
[]=	19	Sn	Vcabezal	K
+	19	Vcabezal	E1	T29
=	19	T29	-	Vcabezal
jump	19	-	-	J5
==	20	T3	Sn	T30
if-false	20	T30	-	J94
[]=	20	So	Vcabezal	K
+	20	Vcabezal	E1	T31
=	20	T31	-	Vcabezal
jump	20	-	-	J5
==	21	T3	So	T32
if-false	21	T32	-	J100
[]=	21	Sp	Vcabezal	K
+	21	Vcabezal	E1	T33
=	21	T33	-	Vcabezal
jump	21	-	-	J5
==	22	T3	Sp	T34
if-false	22	T34	-	J106
[]=	22	Sq	Vcabezal	K
+	22	Vcabezal	E1	T35
=	22	T35	-	Vcabezal
jump	22	-	-	J5
==	23	T3	Sq	T36
if-false	23	T36	-	J112
[]=	23	Sr	Vcabezal	K
+	23	Vcabezal	E1	T37
=	23	T37	-	Vcabezal
jump	23	-	-	J5
==	24	T3	Sr	T38
if-false	24	T38	-	J118
[]=	24	Ss	Vcabezal	K
+	24	Vcabezal	E1	T39
=	24	T39	-	Vcabezal
jump	24	-	-	J5
==	25	T3	Ss	T40
if-false	25	T40	-	J124
[]=	25	St	Vcabezal	K
+	25	Vcabezal	E1	T41
=	25	T41	-	Vcabezal
jump	25	-	-	J5
==	26	T3	St	T42
if-false	26	T42	-	J130
[]=	26	Su	Vcabezal	K
+	26	Vcabezal	E1	T43
=	26	T43	-	Vcabezal
jump	26	-	-	J5
==	27	T3	Su	T44
if-false	27	T44	-	J136
[]=	27	Sv	Vcabezal	K
+	27	Vcabezal	E1	T45
=	27	T45	-	Vcabezal
jump	27	-	-	J5
==	28	T3	Sv	T46
if-false	28	T46	-	J142
[]=	28	Sw	Vcabezal	K
+	28	Vcabezal	E1	T47
=	28	T47	-	Vcabezal
jump	28	-	-	J5
==	29	T3	Sw	T48
if-false	29	T48	-	J148
[]=	29	Sx	Vcabezal	K
+	29	Vcabezal	E1	T49
=	29	T49	-	Vcabezal
jump	29	-	-	J5
==	30	T3	Sx	T50
if-false	30	T50	-	J154
[]=	30	Sy	Vcabezal	K
+	30	Vcabezal	E1	T51
=	30	T51	-	Vcabezal
jump	30	-	-	J5
==	31	T3	Sy	T52
if-false	31	T52	-	J160
[]=	31	Sz	Vcabezal	K
+	31	Vcabezal	E1	T53
=	31	T53	-	Vcabezal
jump	31	-	-	J5
==	32	T3	Sz	T54
if-false	32	T54	-	J166
[]=	32	Sa	Vcabezal	K
+	32	Vcabezal	E1	T55
=	32	T55	-	Vcabezal
jump	32	-	-	J5
==	33	T3	Sblank	T56
if-false	33	T56	-	J170
[]=	33	Sblank	Vcabezal	K
ret	33	Btrue	-	-
ret	3	Bfalse	-	-
MAQUINA	Descifrar	170
=	37	Vcadena	-	K
=	37	E0	-	Vcabezal
=	37	E0	-	Vpasos
=	37	Vmaximo	-	Vlimite
<	40	Vpasos	Vlimite	T1
if-false	40	T1	-	J170
+	40	Vpasos	E1	T2
=	40	T2	-	Vpasos
=[]	40	K	Vcabezal	T3
==	41	T3	Sa	T4
if-false	41	T4	-	J16
[]=	41	Sz	Vcabezal	K
+	41	Vcabezal	E1	T5
=	41	T5	-	Vcabezal
jump	41	-	-	J5
==	42	T3	Sb	T6
if-false	42	T6	-	J22
[]=	42	Sa	Vcabezal	K
+	42	Vcabezal	E1	T7
=	42	T7	-	Vcabezal
jump	42	-	-	J5
==	43	T3	Sc	T8
if-false	43	T8	-	J28
[]=	43	Sb	Vcabezal	K
+	43	Vcabezal	E1	T9
=	43	T9	-	Vcabezal
jump	43	-	-	J5
==	44	T3	Sd	T10
if-false	44	T10	-	J34
[]=	44	Sc	Vcabezal	K
+	44	Vcabezal	E1	T11
=	44	T11	-	Vcabezal
jump	44	-	-	J5
==	45	T3	Se	T12
if-false	45	T12	-	J40
[]=	45	Sd	Vcabezal	K
+	45	Vcabezal	E1	T13
=	45	T13	-	Vcabezal
jump	45	-	-	J5
==	46	T3	Sf	T14
if-false	46	T14	-	J46
[]=	46	Se	Vcabezal	K
+	46	Vcabezal	E1	T15
=	46	T15	-	Vcabezal
jump	46	-	-	J5
==	47	T3	Sg	T16
if-false	47	T16	-	J52
[]=	47	Sf	Vcabezal	K
+	47	Vcabezal	E1	T17
=	47	T17	-	Vcabezal
jump	47	-	-	J5
==	48	T3	Sh	T18
if-false	48	T18	-	J58
[]=	48	Sg	Vcabezal	K
+	48	Vcabezal	E1	T19
=	48	T19	-	Vcabezal
jump	48	-	-	J5
==	49	T3	Si	T20
if-false	49	T20	-	J64
[]=	49	Sh	Vcabezal	K
+	49	Vcabezal	E1	T21
=	49	T21	-	Vcabezal
jump	49	-	-	J5
==	50	T3	Sj	T22
if-false	50	T22	-	J70
[]=	50	Si	Vcabezal	K
+	50	Vcabezal	E1	T23
=	50	T23	-	Vcabezal
jump	50	-	-	J5
==	51	T3	Sk	T24
if-false	51	T24	-	J76
[]=	51	Sj	Vcabezal	K
+	51	Vcabezal	E1	T25
=	51	T25	-	Vcabezal
jump	51	-	-	J5
==	52	T3	Sl	T26
if-false	52	T26	-	J82
[]=	52	Sk	Vcabezal	K
+	52	Vcabezal	E1	T27
=	52	T27	-	Vcabezal
jump	52	-	-	J5
==	53	T3	Sm	T28
if-false	53	T28	-	J88
[]=	53	Sl	Vcabezal	K
+	53	Vcabezal	E1	T29
=	53	T29	-	Vcabezal
jump	53	-	-	J5
==	54	T3	Sn	T30
if-false	54	T30	-	J94
[]=	54	Sm	Vcabezal	K
+	54	Vcabezal	E1	T31
=	54	T31	-	Vcabezal
jump	54	-	-	J5
==	55	T3	So	T32
if-false	55	T32	-	J100
[]=	55	Sn	Vcabezal	K
+	55	Vcabezal	E1	T33
=	55	T33	-	Vcabezal
jump	55	-	-	J5
==	56	T3	Sp	T34
if-false	56	T34	-	J106
[]=	56	So	Vcabezal	K
+	56	Vcabezal	E1	T35
=	56	T35	-	Vcabezal
jump	56	-	-	J5
==	57	T3	Sq	T36
if-false	57	T36	-	J112
[]=	57	Sp	Vcabezal	K
+	57	Vcabezal	E1	T37
=	57	T37	-	Vcabezal
jump	57	-	-	J5
==	58	T3	Sr	T38
if-false	58	T38	-	J118
[]=	58	Sq	Vcabezal	K
+	58	Vcabezal	E1	T39
=	58	T39	-	Vcabezal
jump	58	-	-	J5
==	59	T3	Ss	T40
if-false	59	T40	-	J124
[]=	59	Sr	Vcabezal	K
+	59	Vcabezal	E1	T41
=	59	T41	-	Vcabezal
jump	59	-	-	J5
==	60	T3	St	T42
if-false	60	T42	-	J130
[]=	60	Ss	Vcabezal	K
+	60	Vcabezal	E1	T43
=	60	T43	-	Vcabezal
jump	60	-	-	J5
==	61	T3	Su	T44
if-false	61	T44	-	J136
[]=	61	St	Vcabezal	K
+	61	Vcabezal	E1	T45
=	61	T45	-	Vcabezal
jump	61	-	-	J5
==	62	T3	Sv	T46
if-false	62	T46	-	J142
[]=	62	Su	Vcabezal	K
+	62	Vcabezal	E1	T47
=	62	T47	-	Vcabezal
jump	62	-	-	J5
==	63	T3	Sw	T48
if-false	63	T48	-	J148
[]=	63	Sv	Vcabezal	K
+	63	Vcabezal	E1	T49
=	63	T49	-	Vcabezal
jump	63	-	-	J5
==	64	T3	Sx	T50
if-false	64	T50	-	J154
[]=	64	Sw	Vcabezal	K
+	64	Vcabezal	E1	T51
=	64	T51	-	Vcabezal
jump	64	-	-	J5
==	65	T3	Sy	T52
if-false	65	T52	-	J160
[]=	65	Sx	Vcabezal	K
+	65	Vcabezal	E1	T53
=	65	T53	-	Vcabezal
jump	65	-	-	J5
==	66	T3	Sz	T54
if-false	66	T54	-	J166
[]=	66	Sy	Vcabezal	K
+	66	Vcabezal	E1	T55
=	66	T55	-	Vcabezal
jump	66	-	-	J5
==	67	T3	Sblank	T56
if-false	67	T56	-	J170
[]=	67	Sblank	Vcabezal	K
ret	67	Btrue	-	-
ret	37	Bfalse	-	-
MAQUINA	Comparar	326
=	73	Vcadena	-	K
=	73	E0	-	Vcabezal
=	73	E0	-	Vpasos
=	73	Vmaximo	-	Vlimite
<	76	Vpasos	Vlimite	T1
if-false	76	T1	-	J326
+	76	Vpasos	E1	T2
=	76	T2	-	Vpasos
=[]	76	K	Vcabezal	T3
==	77	T3	SX	T4
if-false	77	T4	-	J16
[]=	77	SX	Vcabezal	K
+	77	Vcabezal	E1	T5
=	77	T5	-	Vcabezal
jump	77	-	-	J5
==	78	T3	St	T6
if-false	78	T6	-	J22
[]=	78	SX	Vcabezal	K
+	78	Vcabezal	E1	T7
=	78	T7	-	Vcabezal
jump	78	-	-	J64
==	79	T3	Su	T8
if-false	79	T8	-	J28
[]=	79	SX	Vcabezal	K
+	79	Vcabezal	E1	T9
=	79	T9	-	Vcabezal
jump	79	-	-	J97
==	80	T3	Sr	T10
if-false	80	T10	-	J34
[]=	80	SX	Vcabezal	K
+	80	Vcabezal	E1	T11
=	80	T11	-	Vcabezal
jump	80	-	-	J130
==	81	T3	Sl	T12
if-false	81	T12	-	J40
[]=	81	SX	Vcabezal	K
+	81	Vcabezal	E1	T13
=	81	T13	-	Vcabezal
jump	81	-	-	J163
==	82	T3	Sa	T14
if-false	82	T14	-	J46
[]=	82	SX	Vcabezal	K
+	82	Vcabezal	E1	T15
=	82	T15	-	Vcabezal
jump	82	-	-	J196
==	83	T3	Sn	T16
if-false	83	T16	-	J52
[]=	83	SX	Vcabezal	K
+	83	Vcabezal	E1	T17
=	83	T17	-	Vcabezal
jump	83	-	-	J229
==	84	T3	Sg	T18
if-false	84	T18	-	J58
[]=	84	SX	Vcabezal	K
+	84	Vcabezal	E1	T19
=	84	T19	-	Vcabezal
jump	84	-	-	J262
==	85	T3	S0	T20
if-false	85	T20	-	J326
[]=	85	S0	Vcabezal	K
+	85	Vcabezal	E1	T21
=	85	T21	-	Vcabezal
jump	85	-	-	J311
<	87	Vpasos	Vlimite	T22
if-false	87	T22	-	J326
+	87	Vpasos	E1	T23
=	87	T23	-	Vpasos
=[]	87	K	Vcabezal	T24
==	88	T24	S0	T25
if-false	88	T25	-	J75
[]=	88	S0	Vcabezal	K
+	88	Vcabezal	E1	T26
=	88	T26	-	Vcabezal
jump	88	-	-	J80
!=	89	T24	Sblank	T27
if-false	89	T27	-	J326
+	89	Vcabezal	E1	T28
=	89	T28	-	Vcabezal
jump	89	-	-	J64
<	91	Vpasos	Vlimite	T29
if-false	91	T29	-	J326
+	91	Vpasos	E1	T30
=	91	T30	-	Vpasos
=[]	91	K	Vcabezal	T31
==	92	T31	SX	T32
if-false	92	T32	-	J91
[]=	92	SX	Vcabezal	K
+	92	Vcabezal	E1	T33
=	92	T33	-	Vcabezal
jump	92	-	-	J80
==	93	T31	St	T34
if-false	93	T34	-	J326
[]=	93	SX	Vcabezal	K
-	93	Vcabezal	E1	T35
=	93	T35	-	Vcabezal
jump	93	-	-	J295
<	95	Vpasos	Vlimite	T36
if-false	95	T36	-	J326
+	95	Vpasos	E1	T37
=	95	T37	-	Vpasos
=[]	95	K	Vcabezal	T38
==	96	T38	S0	T39
if-false	96	T39	-	J108
[]=	96	S0	Vcabezal	K
+	96	Vcabezal	E1	T40
=	96	T40	-	Vcabezal
jump	96	-	-	J113
!=	97	T38	Sblank	T41
if-false	97	T41	-	J326
+	97	Vcabezal	E1	T42
=	97	T42	-	Vcabezal
jump	97	-	-	J97
<	99	Vpasos	Vlimite	T43
if-false	99	T43	-	J326
+	99	Vpasos	E1	T44
=	99	T44	-	Vpasos
=[]	99	K	Vcabezal	T45
==	100	T45	SX	T46
if-false	100	T46	-	J124
[]=	100	SX	Vcabezal	K
+	100	Vcabezal	E1	T47
=	100	T47	-	Vcabezal
jump	100	-	-	J113
==	101	T45	Su	T48
if-false	101	T48	-	J326
[]=	101	SX	Vcabezal	K
-	101	Vcabezal	E1	T49
=	101	T49	-	Vcabezal
jump	101	-	-	J295
<	103	Vpasos	Vlimite	T50
if-false	103	T50	-	J326
+	103	Vpasos	E1	T51
=	103	T51	-	Vpasos
=[]	103	K	Vcabezal	T52
==	104	T52	S0	T53
if-false	104	T53	-	J141
[]=	104	S0	Vcabezal	K
+	104	Vcabezal	E1	T54
=	104	T54	-	Vcabezal
jump	104	-	-	J146
!=	105	T52	Sblank	T55
if-false	105	T55	-	J326
+	105	Vcabezal	E1	T56
=	105	T56	-	Vcabezal
jump	105	-	-	J130
<	107	Vpasos	Vlimite	T57
if-false	107	T57	-	J326
+	107	Vpasos	E1	T58
=	107	T58	-	Vpasos
=[]	107	K	Vcabezal	T59
==	108	T59	SX	T60
if-false	108	T60	-	J157
[]=	108	SX	Vcabezal	K
+	108	Vcabezal	E1	T61
=	108	T61	-	Vcabezal
jump	108	-	-	J146
==	109	T59	Sr	T62
if-false	109	T62	-	J326
[]=	109	SX	Vcabezal	K
-	109	Vcabezal	E1	T63
=	109	T63	-	Vcabezal
jump	109	-	-	J295
<	111	Vpasos	Vlimite	T64
if-false	111	T64	-	J326
+	111	Vpasos	E1	T65
=	111	T65	-	Vpasos
=[]	111	K	Vcabezal	T66
==	112	T66	S0	T67
if-false	112	T67	-	J174
[]=	112	S0	Vcabezal	K
+	112	Vcabezal	E1	T68
=	112	T68	-	Vcabezal
jump	112	-	-	J179
!=	113	T66	Sblank	T69
if-false	113	T69	-	J326
+	113	Vcabezal	E1	T70
=	113	T70	-	Vcabezal
jump	113	-	-	J163
<	115	Vpasos	Vlimite	T71
if-false	115	T71	-	J326
+	115	Vpasos	E1	T72
=	115	T72	-	Vpasos
=[]	115	K	Vcabezal	T73
==	116	T73	SX	T74
if-false	116	T74	-	J190
[]=	116	SX	Vcabezal	K
+	116	Vcabezal	E1	T75
=	116	T75	-	Vcabezal
jump	116	-	-	J179
==	117	T73	Sl	T76
if-false	117	T76	-	J326
[]=	117	SX	Vcabezal	K
-	117	Vcabezal	E1	T77
=	117	T77	-	Vcabezal
jump	117	-	-	J295
<	119	Vpasos	Vlimite	T78
if-false	119	T78	-	J326
+	119	Vpasos	E1	T79
=	119	T79	-	Vpasos
=[]	119	K	Vcabezal	T80
==	120	T80	S0	T81
if-false	120	T81	-	J207
[]=	120	S0	Vcabezal	K
+	120	Vcabezal	E1	T82
=	120	T82	-	Vcabezal
jump	120	-	-	J212
!=	121	T80	Sblank	T83
if-false	121	T83	-	J326
+	121	Vcabezal	E1	T84
=	121	T84	-	Vcabezal
jump	121	-	-	J196
<	123	Vpasos	Vlimite	T85
if-false	123	T85	-	J326
+	123	Vpasos	E1	T86
=	123	T86	-	Vpasos
=[]	123	K	Vcabezal	T87
==	124	T87	SX	T88
if-false	124	T88	-	J223
[]=	124	SX	Vcabezal	K
+	124	Vcabezal	E1	T89
=	124	T89	-	Vcabezal
jump	124	-	-	J212
==	125	T87	Sa	T90
if-false	125	T90	-	J326
[]=	125	SX	Vcabezal	K
-	125	Vcabezal	E1	T91
=	125	T91	-	Vcabezal
jump	125	-	-	J295
<	127	Vpasos	Vlimite	T92
if-false	127	T92	-	J326
+	127	Vpasos	E1	T93
=	127	T93	-	Vpasos
=[]	127	K	Vcabezal	T94
==	128	T94	S0	T95
if-false	128	T95	-	J240
[]=	128	S0	Vcabezal	K
+	128	Vcabezal	E1	T96
=	128	T96	-	Vcabezal
jump	128	-	-	J245
!=	129	T94	Sblank	T97
if-false	129	T97	-	J326
+	129	Vcabezal	E1	T98
=	129	T98	-	Vcabezal
jump	129	-	-	J229
<	131	Vpasos	Vlimite	T99
if-false	131	T99	-	J326
+	131	Vpasos	E1	T100
=	131	T100	-	Vpasos
=[]	131	K	Vcabezal	T101
==	132	T101	SX	T102
if-false	132	T102	-	J256
[]=	132	SX	Vcabezal	K
+	132	Vcabezal	E1	T103
=	132	T103	-	Vcabezal
jump	132	-	-	J245
==	133	T101	Sn	T104
if-false	133	T104	-	J326
[]=	133	SX	Vcabezal	K
-	133	Vcabezal	E1	T105
=	133	T105	-	Vcabezal
jump	133	-	-	J295
<	135	Vpasos	Vlimite	T106
if-false	135	T106	-	J326
+	135	Vpasos	E1	T107
=	135	T107	-	Vpasos
=[]	135	K	Vcabezal	T108
==	136	T108	S0	T109
if-false	136	T109	-	J273
[]=	136	S0	Vcabezal	K
+	136	Vcabezal	E1	T110
=	136	T110	-	Vcabezal
jump	136	-	-	J278
!=	137	T108	Sblank	T111
if-false	137	T111	-	J326
+	137	Vcabezal	E1	T112
=	137	T112	-	Vcabezal
jump	137	-	-	J262
<	139	Vpasos	Vlimite	T113
if-false	139	T113	-	J326
+	139	Vpasos	E1	T114
=	139	T114	-	Vpasos
=[]	139	K	Vcabezal	T115
==	140	T115	SX	T116
if-false	140	T116	-	J289
[]=	140	SX	Vcabezal	K
+	140	Vcabezal	E1	T117
=	140	T117	-	Vcabezal
jump	140	-	-	J278
==	141	T115	Sg	T118
if-false	141	T118	-	J326
[]=	141	SX	Vcabezal	K
-	141	Vcabezal	E1	T119
=	141	T119	-	Vcabezal
jump	141	-	-	J295
<	143	Vpasos	Vlimite	T120
if-false	143	T120	-	J326
+	143	Vpasos	E1	T121
=	143	T121	-	Vpasos
=[]	143	K	Vcabezal	T122
==	145	T122	Sblank	T123
if-false	145	T123	-	J306
[]=	145	Sblank	Vcabezal	K
+	145	Vcabezal	E1	T124
=	145	T124	-	Vcabezal
jump	145	-	-	J5
!=	144	T122	Sblank	T125
if-false	144	T125	-	J326
-	144	Vcabezal	E1	T126
=	144	T126	-	Vcabezal
jump	144	-	-	J295
<	147	Vpasos	Vlimite	T127
if-false	147	T127	-	J326
+	147	Vpasos	E1	T128
=	147	T128	-	Vpasos
=[]	147	K	Vcabezal	T129
==	148	T129	SX	T130
if-false	148	T130	-	J322
[]=	148	SX	Vcabezal	K
+	148	Vcabezal	E1	T131
=	148	T131	-	Vcabezal
jump	148	-	-	J311
==	149	T129	Sblank	T132
if-false	149	T132	-	J326
[]=	149	Sblank	Vcabezal	K
ret	149	Btrue	-	-
ret	73	Bfalse	-	-
PRINCIPAL	46
=	153	Cturlang	-	Vmensaje
=	154	E1	-	Vvueltas
=	155	E500	-	Vlimite
=	156	Vmensaje	-	Vcifrado
=	157	E0	-	Vi
<	158	Vi	Vvueltas	T1
if-false	158	T1	-	J16
param	159	Vcifrado	-	-
param	159	Vlimite	-	-
call	159	FCifrar	E2	T2
=	159	K	-	T3
=	159	T3	-	Vcifrado
+	160	Vi	E1	T4
=	160	T4	-	Vi
jump	158	-	-	J6
+	162	CCifrado: 	Vcifrado	T5
param	162	T5	-	-
call	162	Fprint	E1	-
=	163	Vcifrado	-	Vdescifrado
=	164	E0	-	Vi
<	165	Vi	Vvueltas	T6
if-false	165	T6	-	J31
param	166	Vdescifrado	-	-
param	166	Vlimite	-	-
call	166	FDescifrar	E2	T7
=	166	K	-	T8
=	166	T8	-	Vdescifrado
+	167	Vi	E1	T9
=	167	T9	-	Vi
jump	165	-	-	J21
+	169	CDescifrado: 	Vdescifrado	T10
param	169	T10	-	-
call	169	Fprint	E1	-
+	170	Vmensaje	C0	T11
+	170	T11	Vdescifrado	T12
param	170	T12	-	-
param	170	Vlimite	-	-
call	170	FComparar	E2	T13
=	170	T13	-	Vcorrecto
if-false	171	Vcorrecto	-	J44
param	172	CCoincide con el original	-	-
call	172	Fprint	E1	-
jump	171	-	-	J46
param	174	CNo coincide con el original	-	-
call	174	Fprint	E1	-
ret	0	-	-	-
FIN
)TURC"},
    {"factorial", R"TURC(TURC	1
NOMBRE	factorial.tur
FUENTE	8
int n = 5;
int f = 1;
int i = 1;
while (i <= n) {
    f = f * i;
    i = i + 1;
}
print("factorial de " + n + " = " + f);
VARS	3
n	int
f	int
i	int
MAQUINAS	0
PRINCIPAL	18
=	1	E5	-	Vn
=	2	E1	-	Vf
=	3	E1	-	Vi
<=	4	Vi	Vn	T1
if-false	4	T1	-	J11
*	5	Vf	Vi	T2
=	5	T2	-	Vf
+	6	Vi	E1	T3
=	6	T3	-	Vi
jump	4	-	-	J4
string	8	Vn	-	T4
+	8	Cfactorial de 	T4	T5
+	8	T5	C = 	T6
string	8	Vf	-	T7
+	8	T6	T7	T8
param	8	T8	-	-
call	8	Fprint	E1	-
ret	0	-	-	-
FIN
)TURC"},
    {"fibonacci", R"TURC(TURC	1
NOMBRE	fibonacci.tur
FUENTE	11
int a = 0;
int b = 1;
int t = 0;
int i = 0;
while (i < 10) {
    print(a);
    t = a + b;
    a = b;
    b = t;
    i = i + 1;
}
VARS	4
a	int
b	int
t	int
i	int
MAQUINAS	0
PRINCIPAL	16
=	1	E0	-	Va
=	2	E1	-	Vb
=	3	E0	-	Vt
=	4	E0	-	Vi
<	5	Vi	E10	T1
if-false	5	T1	-	J16
param	6	Va	-	-
call	6	Fprint	E1	-
+	7	Va	Vb	T2
=	7	T2	-	Vt
=	8	Vb	-	Va
=	9	Vt	-	Vb
+	10	Vi	E1	T3
=	10	T3	-	Vi
jump	5	-	-	J5
ret	0	-	-	-
FIN
)TURC"},
    {"sumar_uno", R"TURC(TURC	1
NOMBRE	sumar_uno.tur
FUENTE	15
machine SumarUno {
    start q0
    accept fin
    state q0 {
        1 -> 1, R, q0
        blank -> 1, S, fin
    }
}

print(run SumarUno("11", 100));
print(output SumarUno("11", 100));
print(output SumarUno("", 100));
print(output SumarUno(repeat("1", 5), 100));
print(run SumarUno("111", 2));
print(run SumarUno("1a1", 100));
VARS	0
MAQUINAS	1
MAQUINA	SumarUno	20
=	1	Vcadena	-	K
=	1	E0	-	Vcabezal
=	1	E0	-	Vpasos
=	1	Vmaximo	-	Vlimite
<	4	Vpasos	Vlimite	T1
if-false	4	T1	-	J20
+	4	Vpasos	E1	T2
=	4	T2	-	Vpasos
=[]	4	K	Vcabezal	T3
==	5	T3	S1	T4
if-false	5	T4	-	J16
[]=	5	S1	Vcabezal	K
+	5	Vcabezal	E1	T5
=	5	T5	-	Vcabezal
jump	5	-	-	J5
==	6	T3	Sblank	T6
if-false	6	T6	-	J20
[]=	6	S1	Vcabezal	K
ret	6	Btrue	-	-
ret	1	Bfalse	-	-
PRINCIPAL	37
param	10	C11	-	-
param	10	E100	-	-
call	10	FSumarUno	E2	T1
param	10	T1	-	-
call	10	Fprint	E1	-
param	11	C11	-	-
param	11	E100	-	-
call	11	FSumarUno	E2	T2
=	11	K	-	T3
param	11	T3	-	-
call	11	Fprint	E1	-
param	12	C	-	-
param	12	E100	-	-
call	12	FSumarUno	E2	T4
=	12	K	-	T5
param	12	T5	-	-
call	12	Fprint	E1	-
param	13	C1	-	-
param	13	E5	-	-
call	13	Frepeat	E2	T6
param	13	T6	-	-
param	13	E100	-	-
call	13	FSumarUno	E2	T7
=	13	K	-	T8
param	13	T8	-	-
call	13	Fprint	E1	-
param	14	C111	-	-
param	14	E2	-	-
call	14	FSumarUno	E2	T9
param	14	T9	-	-
call	14	Fprint	E1	-
param	15	C1a1	-	-
param	15	E100	-	-
call	15	FSumarUno	E2	T10
param	15	T10	-	-
call	15	Fprint	E1	-
ret	0	-	-	-
FIN
)TURC"},
};

inline const int NUM_PROGRAMAS = 7;
