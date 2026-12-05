/*
 * Taller WebAssembly - Calculadora científica
 * Implementación de potencia y factorial.
 */
#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#define WASM_EXPORT EMSCRIPTEN_KEEPALIVE
#else
#define WASM_EXPORT
#endif

#include <math.h>

WASM_EXPORT
double sumar(double a, double b) {
    return a + b;
}

WASM_EXPORT
double restar(double a, double b) {
    return a - b;
}

WASM_EXPORT
double multiplicar(double a, double b) {
    return a * b;
}

WASM_EXPORT
double dividir(double a, double b) {
    if (b == 0.0) {
        if (a == 0.0) return NAN;
        return (a > 0.0) ? INFINITY : -INFINITY;
    }
    return a / b;
}

/* Actividad 2.1: potencia */
WASM_EXPORT
double potencia(double base, double exponente) {
    if (exponente == 0.0) {
        return 1.0;
    }

    return pow(base, exponente);
}

/* Actividad 2.2: factorial */
WASM_EXPORT
double factorial(double n) {
    if (isnan(n) || n < 0.0) {
        return NAN;
    }

    if (n > 170.0) {
        return INFINITY;
    }

    if (floor(n) != n) {
        return NAN;
    }

    if (n == 0.0 || n == 1.0) {
        return 1.0;
    }

    double resultado = 1.0;
    for (int i = 2; i <= (int)n; i++) {
        resultado *= (double)i;
    }

    return resultado;
}
