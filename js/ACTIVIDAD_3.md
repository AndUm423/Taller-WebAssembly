# Cambios para `js/app.js` — Actividad 3

En `ejecutarCalculo()`, reemplaza el bloque `case 'potencia'` que contiene el `alert` por:

```javascript
case 'potencia':
  if (typeof state.wasmExports.potencia !== 'function') {
    agregarLog('La función potencia no está disponible en WebAssembly.', 'error');
    return;
  }
  resultado = state.wasmExports.potencia(prev, current);
  agregarLog(`WASM: potencia(${prev}, ${current}) => ${resultado}`, 'wasm');
  break;
```

En `ejecutarOperacionCientifica(tipo)`, reemplaza el bloque del `if (tipo === 'factorial')` que contiene el `alert` por:

```javascript
if (tipo === 'factorial') {
  if (typeof state.wasmExports.factorial !== 'function') {
    agregarLog('La función factorial no está disponible en WebAssembly.', 'error');
    return;
  }
  resultado = state.wasmExports.factorial(valor);
  agregarLog(`WASM: factorial(${valor}) => ${resultado}`, 'wasm');
  state.previousOperand = `${valor}!`;
}
```

No reemplaces el resto de `app.js`: la carga del módulo, el formato de resultados, el benchmark y los eventos ya están implementados en el repositorio base.

Después de guardar, compila el módulo y recarga la aplicación con `Ctrl + F5`. El panel debe mostrar `Implementada y Activa` para potencia y factorial.
