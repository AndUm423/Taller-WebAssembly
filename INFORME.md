# Informe de taller: Calculadora científica con WebAssembly

**Estudiante:** ____________________________________  
**Asignatura:** Desarrollo de Software / Tecnologías Web  
**Fecha:** _________________________________________  
**Navegador y versión:** ____________________________  
**Sistema operativo:** ______________________________

## 1. Objetivo

Implementar las operaciones de potencia y factorial en lenguaje C, compilarlas a WebAssembly e integrarlas con una interfaz desarrollada en JavaScript. También se busca comprobar el comportamiento de las operaciones frente a entradas límite y comparar el tiempo de ejecución de JavaScript y WebAssembly.

## 2. Desarrollo

### Actividad 1. Reconocimiento del módulo

Se inició el servidor local mediante Docker y se abrió la aplicación desde `http://localhost:8000`, evitando la ejecución directa con `file://`. Se comprobó la operación de suma con los valores 8 y 7.

En las herramientas de desarrollo del navegador se inspeccionó el módulo WebAssembly y se localizó la instrucción `f64.add`, utilizada para realizar la suma de valores de punto flotante de 64 bits.

**Resultado de la comprobación:** ___________________________________________

### Actividad 2. Implementación en C

La función `potencia` utiliza `pow()` de la biblioteca `math.h`. Cuando el exponente es cero retorna 1.0. Para una base negativa y un exponente decimal, la función matemática devuelve `NAN`, debido a que el resultado no pertenece al conjunto de los números reales.

La función `factorial` valida que el argumento sea un entero no negativo. Los valores negativos y los números con parte decimal se rechazan mediante `NAN`. Los casos 0 y 1 retornan 1.0. Para valores superiores a 170 se retorna `INFINITY` antes de iniciar el ciclo, evitando iteraciones innecesarias y bloqueos de la interfaz.

### Actividad 3. Compilación e integración

El archivo `src/calculator.c` se compiló con Emscripten dentro de Docker para generar `solucion/calculator.wasm`. En `js/app.js` se conectaron las funciones exportadas `potencia` y `factorial` con los eventos de la calculadora.

JavaScript se encarga de recibir las entradas, actualizar la pantalla y gestionar los eventos. WebAssembly ejecuta las operaciones matemáticas y devuelve los resultados a la interfaz.

**Comprobaciones en la interfaz:**

| Operación | Resultado esperado | Resultado observado |
|---|---:|---:|
| 2^8 | 256 | __________ |
| 5! | 120 | __________ |

### Actividad 4. Pruebas de validación

Completar la columna de resultado después de ejecutar la suite sobre el módulo compilado (`solucion/calculator.wasm`).

| Caso | Resultado esperado | Resultado obtenido | Estado |
|---|---|---|---|
| CP-01 — 15.5 + 4.5 | 20 | __________ | __________ |
| CP-02 — 8 / 0 | Infinity | __________ | __________ |
| CP-03 — 0 / 0 | NaN | __________ | __________ |
| CP-04 — 0! | 1 | __________ | __________ |
| CP-05 — (-4)! | NaN | __________ | __________ |
| CP-06 — 5.5! | NaN | __________ | __________ |
| CP-07 — 170! | 7.2574e+306 aprox. | __________ | __________ |
| CP-08 — 171! | Infinity | __________ | __________ |
| CP-09 — 50^0 | 1 | __________ | __________ |
| CP-10 — 0.5^(-2) | 4 | __________ | __________ |
| CP-11 — (-4)^0.5 | NaN | __________ | __________ |
| CP-12 — 1000000000! | Infinity, sin demora prolongada | __________ | __________ |

**Total de casos aprobados:** ____ / 12

#### Explicación de los casos solicitados

- **CP-06:** El factorial clásico está definido para enteros no negativos. Como 5.5 tiene parte decimal, la condición `floor(n) != n` se cumple y la función retorna `NAN`, en lugar de convertir el valor a 5.
- **CP-08:** El factorial de 171 supera el rango representable por un `double` finito. Por eso la función retorna `INFINITY` al detectar que la entrada es mayor que 170.
- **CP-12:** La validación `n > 170.0` se realiza antes del ciclo. Así se evita intentar ejecutar mil millones de iteraciones y se retorna `INFINITY` de inmediato.

### Actividad 5. Benchmark y preguntas de cierre

Registrar los promedios que aparecen en el panel de benchmark. Los tiempos dependen del navegador, el procesador y las condiciones de ejecución; por eso deben anotarse los valores obtenidos en el equipo utilizado.

| Operación | JavaScript (promedio) | WebAssembly (promedio) |
|---|---:|---:|
| Suma básica | ______ ms | ______ ms |
| Factorial iterativo | ______ ms | ______ ms |

**1. ¿Qué tarea corresponde a JavaScript y cuál a WebAssembly en este proyecto?**

JavaScript gestiona la interfaz, los eventos de los botones, la validación de las entradas y la actualización de la pantalla. WebAssembly se encarga de ejecutar las operaciones matemáticas implementadas en C y devolver sus resultados.

**2. ¿Por qué 5.5! se rechaza y 171! produce infinito?**

5.5! se rechaza porque el factorial implementado solo acepta enteros no negativos. En cambio, 171! sí corresponde a un entero válido, pero su resultado supera el rango finito de un número `double`, por lo que se representa como infinito.

**3. Según las mediciones, ¿cuál fue más rápido en suma y factorial? ¿La diferencia incluye un cambio de contexto del sistema operativo?**

En la suma, el menor tiempo registrado fue el de ____________________. En el factorial, el menor tiempo fue el de ____________________. La diferencia medida corresponde al tiempo de ejecución de las llamadas y operaciones dentro del mismo proceso del navegador; no implica necesariamente un cambio de contexto del sistema operativo. La llamada desde JavaScript a WebAssembly sí tiene un costo de cruce entre ambos entornos de ejecución.

## 3. Conclusión

La práctica permitió integrar código C compilado a WebAssembly con una interfaz web controlada desde JavaScript. La separación de responsabilidades facilitó mantener la interacción con el usuario en JavaScript y ejecutar las operaciones matemáticas en el módulo WASM.

Las pruebas de borde muestran la importancia de validar el dominio de las operaciones y controlar los límites de representación numérica. En particular, comprobar el valor antes de iniciar el ciclo del factorial evita cálculos innecesarios que podrían afectar la respuesta de la página.

La comparación de rendimiento debe interpretarse a partir de las mediciones realizadas en el equipo utilizado. WebAssembly no es necesariamente más rápido en todas las operaciones, ya que también existe un costo asociado a las llamadas entre JavaScript y el módulo.

## 4. Evidencia

**Captura del panel de la aplicación con el módulo activo, las funciones implementadas y los resultados del benchmark:**

_Insertar aquí la captura tomada durante la ejecución._

## 5. Archivos entregados

- `src/calculator.c`: implementación de potencia y factorial.
- `js/app.js`: integración de las funciones de WebAssembly.
- `INFORME.md`: desarrollo, validación, mediciones y conclusiones.
