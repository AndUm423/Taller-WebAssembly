/**
 * ====================================================================
 * TALLER PRÁCTICO DE WEBASSEMBLY - CALCULADORA CIENTÍFICA
 * ====================================================================
 * Archivo: calculator.c
 * Descripción: Módulo en lenguaje C que contiene las funciones matemáticas
 *              exportadas para su ejecución en el navegador mediante WebAssembly.
 * 
 * Compilación a WASM con Docker y Emscripten:
 *   docker run --rm -v "${PWD}:/work" -w /work emscripten/emsdk emcc \
 *        src/calculator.c -O3 --no-entry -s STANDALONE_WASM \
 *        -s "EXPORTED_FUNCTIONS=['_sumar','_restar','_multiplicar','_dividir','_potencia','_factorial']" \
 *        -o solucion/calculator.wasm
 * ====================================================================
 */

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#define WASM_EXPORT EMSCRIPTEN_KEEPALIVE
#else
#define WASM_EXPORT
#endif

#include <math.h>

/* ====================================================================
 * SECCIÓN 1: OPERACIONES BÁSICAS (YA IMPLEMENTADAS)
 * Utiliza estas funciones como referencia de sintaxis y tipos de datos.
 * Nota: El tipo 'double' en C equivale a 'f64' en WebAssembly y al
 *       tipo primitivo Number (IEEE 754 de 64 bits) en JavaScript.
 * ==================================================================== */

/**
 * Realiza la suma de dos números reales.
 */
WASM_EXPORT
double sumar(double a, double b) {
    return a + b;
}

/**
 * Realiza la resta de dos números reales.
 */
WASM_EXPORT
double restar(double a, double b) {
    return a - b;
}

/**
 * Realiza la multiplicación de dos números reales.
 */
WASM_EXPORT
double multiplicar(double a, double b) {
    return a * b;
}

/**
 * Realiza la división de dos números reales.
 * Controla la división por cero retornando NAN (0/0) o INFINITY (a/0).
 */
WASM_EXPORT
double dividir(double a, double b) {
    if (b == 0.0) {
        if (a == 0.0) {
            return NAN;
        }
        return (a > 0.0) ? INFINITY : -INFINITY;
    }
    return a / b;
}


/* ====================================================================
 * SECCIÓN 2: OPERACIONES CIENTÍFICAS (ACTIVIDAD 2 - PARA COMPLETAR)
 * Los estudiantes deben implementar la lógica de las siguientes funciones.
 * ==================================================================== */

/**
 * TODO: Actividad 2.1 - Potencia
 * Calcula base elevada al exponente (base^exponente).
 * 
 * Consideraciones para el estudiante:
 * 1. Puedes utilizar pow(base, exponente) de la librería <math.h> o un ciclo.
 * 2. Considera qué ocurre si el exponente es 0 (debe retornar 1.0).
 * 3. En la aritmética de reales, si la base es negativa y el exponente tiene parte
 *    decimal (ej. (-4)^0.5), el resultado no pertenece a los reales y pow() retornará NAN.
 * 
 * Reemplaza el 'return 0.0;' con tu implementación.
 */
WASM_EXPORT
double potencia(double base, double exponente) {
    if (exponente == 0.0) {
        return 1.0;
    }
    return pow(base, exponente);
}

WASM_EXPORT
double factorial(double n) {
    if (n < 0.0 || floor(n) != n) {
        return NAN;
    }
    if (n > 170.0) {
        return INFINITY;
    }
    if (n == 0.0 || n == 1.0) {
        return 1.0;
    }
    double resultado = 1.0;
    for (double i = 2.0; i <= n; i += 1.0) {
        resultado *= i;
    }
    return resultado;
}