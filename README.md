# Entrega del taller WebAssembly

Esta carpeta contiene los archivos modificados para completar el taller de la calculadora científica.

## Archivos

- `src/calculator.c`: funciones matemáticas implementadas.
- `js/ACTIVIDAD_3.md`: bloques que deben reemplazarse en el `app.js` original.
- `INFORME.md`: informe para completar con los resultados reales de ejecución.

## Integración con el repositorio base

Copia `src/calculator.c` en la carpeta `src` del repositorio original. Aplica los dos bloques indicados en `js/ACTIVIDAD_3.md` sobre el archivo `js/app.js` original. No reemplaces el resto del archivo JavaScript.

Desde PowerShell, en la raíz del repositorio original:

```powershell
.\scripts\build.ps1
docker run --rm -v "${PWD}:/work" -w /work emscripten/emsdk node tests/casos.js solucion/calculator.wasm
```

En otra terminal, inicia el servidor:

```powershell
docker run --rm -p 8000:8000 -v "${PWD}:/work" -w /work emscripten/emsdk python3 -m http.server 8000 --bind 0.0.0.0
```

Abre `http://localhost:8000`, actualiza con `Ctrl + F5`, comprueba `2^8` y `5!`, y ejecuta los dos benchmarks.

## Antes de entregar

Completa en `INFORME.md` los resultados observados de los 12 casos, los promedios del benchmark, el navegador y la captura. No se deben inventar tiempos ni evidencias: dependen de la ejecución en el equipo donde se realiza el taller.
