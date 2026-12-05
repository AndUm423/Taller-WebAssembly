# Informe Taller Práctico: Calculadora Científica con WebAssembly y JavaScript

**Navegador utilizado:** Brave (motor Chromium / V8)

---

## 1. Validación de Casos de Prueba (Actividad 4)

**Total de casos aprobados:** `12/12 casos aprobados`

### Explicación técnica de casos seleccionados:
* **CP-06 (`5.5!` → `Error: Indefinido` / `NaN`):** El factorial clásico está definido únicamente para enteros no negativos ($n \in \mathbb{N}_0$). Al validar `floor(n) != n`, se rechaza la entrada decimal retornando `NAN` en lugar de truncarla silenciosamente a `5!`.
* **CP-08 (`171!` → `Error: Infinito` / `Infinity`):** El valor de $171!$ ($\approx 1.24 \times 10^{309}$) supera el límite máximo representable por un número de punto flotante IEEE 754 de 64 bits (`double` / `f64`, cuyo máximo es $\approx 1.797 \times 10^{308}$), provocando un desbordamiento (*overflow*) hacia `INFINITY`.
* **CP-12 (`1000000000!` → `Error: Infinito` instantáneo):** La condición de guarda `if (n > 170.0) return INFINITY;` detiene la ejecución antes de entrar al ciclo `for`, evitando mil millones de iteraciones innecesarias que bloquearían el hilo principal de la interfaz del navegador.

---

## 2. Resultados del Benchmark (Actividad 5)

Mediciones ejecutadas con fase de calentamiento de `200,000` operaciones y `5` corridas de `2,000,000` operaciones cada una:

| Operación | Promedio JavaScript (ms) | Promedio WebAssembly (ms) | Rango JS (mín / máx) | Rango WASM (mín / máx) |
| :--- | :---: | :---: | :---: | :---: |
| **Suma básica** | `25.3 ms` | `34.0 ms` | `15.3 ms / 33.3 ms` | `29.3 ms / 42.9 ms` |
| **Factorial iterativo** | `49.9 ms` | `56.5 ms` | `46.9 ms / 58.1 ms` | `53.8 ms / 59.8 ms` |

---

## 3. Preguntas de Cierre

1. **¿Qué tarea corresponde a JavaScript y cuál a WebAssembly en este proyecto?**
   JavaScript gestiona la interfaz de usuario, los eventos del DOM, la máquina de estados de la calculadora y el formateo de resultados, mientras que WebAssembly ejecuta el cálculo numérico puro con tipado estricto de 64 bits (`f64`).

2. **¿Por qué `5.5!` se rechaza y `171!` produce infinito?**
   `5.5!` se rechaza (`NaN`) porque el factorial solo está definido para números enteros no negativos (`floor(n) == n`), y `171!` produce `Infinity` porque excede el límite máximo representable en el estándar IEEE 754 de doble precisión ($\approx 1.79 \times 10^{308}$).

3. **Según tus mediciones, ¿cuál fue más rápido en suma y factorial? ¿La diferencia incluye un cambio de contexto del sistema operativo?**
   Según las mediciones obtenidas, **JavaScript fue más rápido tanto en suma (`25.3 ms` vs `34.0 ms`) como en factorial (`49.9 ms` vs `56.5 ms`)**, porque en operaciones cortas invocadas millones de veces desde un bucle en JS domina la sobrecarga de cruce de frontera (*call boundary overhead*) entre JavaScript y WebAssembly frente al código optimizado por el compilador JIT (TurboFan); esta diferencia ocurre dentro del mismo proceso e hilo del motor del navegador, por lo que **no** incluye un cambio de contexto del sistema operativo.

---

## 4. Evidencia Visual

![Captura del panel de la calculadora y resultados del benchmark](./captura.jpg)