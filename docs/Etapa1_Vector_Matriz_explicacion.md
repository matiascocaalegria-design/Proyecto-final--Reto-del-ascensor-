# Etapa 1: Configuracion.h, Vector.h y Matriz.h

Estado: compilado y probado el 9/12/2026 con g++ 13 en Linux (`-std=c++11 -Wall -Wextra -pedantic`, sin advertencias) y también con verificador de memoria (AddressSanitizer + UBSan), sin errores. Resultado: 31 correctas, 0 fallidas. **Todavía no está probado en tu compilador de Windows.**

## Archivos

```text
RetoDelAscensor/
  Configuracion.h
  Vector.h
  Matriz.h
  pruebas/prueba_vector_matriz.cpp   (solo para desarrollo, tiene su propio main)
  docs/Etapa1_Vector_Matriz_explicacion.md
```

Compilar y ejecutar desde la carpeta `RetoDelAscensor`:

```text
g++ -std=c++11 -Wall -o prueba pruebas/prueba_vector_matriz.cpp
prueba.exe        (Windows)   o   ./prueba   (Linux/Mac)
```

La última línea esperada es `Resultado: 31 correctas, 0 fallidas`.

## Origen de cada método

### Vector (TXT, líneas 1202–1439)

| Método | Origen | Qué hace en el juego |
|---|---|---|
| `Vector()` | ORIGINAL | tamano = 0 |
| `agregar(int numero)` | ORIGINAL | Sube un ID al ascensor. Si está lleno (100) no hace nada; el Ascensor debe revisar CAPACIDAD antes. |
| `obtener(int posicion)` | ORIGINAL | Devuelve el ID de esa posición, o -1 si no existe. |
| `modificar(...)` | ORIGINAL | Conservado; por ahora sin uso en el juego. |
| `buscar(int numero)` | ORIGINAL | Útil para pruebas: ¿este ID va a bordo? |
| `eliminarUltimo()` | ORIGINAL | Reutilizado dentro de `eliminarPos`. |
| `getTamano()` | ORIGINAL | Cantidad de pasajeros. |
| `mostrar3()` | ADAPTADO | Con vector vacío el original dejaba `[ ` sin cerrar; ahora imprime `[ ]`. Solo para consola. |
| `eliminarPos(int posicion)` | NUEVO | Inverso de `agregarPos` del docente: desplaza a la izquierda y llama a `eliminarUltimo()`. |
| `vaciar()` | NUEVO | tamano = 0, para reiniciar partida. |

No copié el resto (sumar, ordenar, primos, random...) porque el juego no los usa; siguen en el TXT si alguna vez hacen falta.

### Matriz (TXT, líneas 1631–1749)

| Método | Origen | Qué hace en el juego |
|---|---|---|
| `Matriz()` | ORIGINAL | filas = columnas = 0 |
| `getFilas()`, `getColumnas()` | ORIGINAL | Dimensiones lógicas. |
| `mostrar2()` | ADAPTADO (corregido) | El original incrementaba `i++`/`j++` con variables `f`/`c`: no compilaba. Corregido a `f++`/`c++`. |
| `obtener(fila, columna)` | ADAPTADO | Ahora valida la posición y devuelve -1 si no existe (igual que `Vector::obtener`). |
| `cambiar(fila, columna, numero)` | ADAPTADO | Ahora solo escribe si la posición existe (igual que `Vector::modificar`). |
| `inicializar(f, c, valor)` | NUEVO (basado en `cargarMatrizRandom`) | Fija dimensiones y llena todo con dos `for`. Valida 1..100. En el juego: `inicializar(PISOS, MAX_PERSONAS, -1)`. |
| `agregarEnFila(fila, numero)` | NUEVO | Pone el ID en la primera casilla -1 de la fila (final de la cola). true/false. |
| `eliminarEnFila(fila, columna)` | NUEVO | Desplaza a la izquierda y pone -1 al final; la fila queda sin huecos. |
| `contarFila(fila)` | NUEVO (patrón de `frecFila`) | Cuenta casillas distintas de -1. Fila inválida → 0. |

`cargar`, `cargarMatrizRandom` y `mostrar` no se incluyen porque el juego no los usa (y `mostrar` tenía el mismo error que `mostrar2`).

## Ideas clave para la defensa

1. **Tamaño físico vs. lógico.** `v[100]` y `m[100][100]` son el espacio reservado; `tamano`, `filas` y `columnas` dicen cuánto se usa. Eliminar no borra memoria: solo reduce `tamano` o pone -1.
2. **¿Por qué -1 y no 0?** Porque el ID 0 es una persona real. -1 significa "vacío" en la matriz y "posición inválida" en `obtener`. En ambos casos quiere decir "aquí no hay una persona".
3. **Cola FIFO por piso.** Se agrega al final (`agregarEnFila`) y se saca del inicio (`eliminarEnFila(piso, 0)`); al desplazar, el siguiente queda en la columna 0.
4. **Eliminar sin saltarse elementos.** Al eliminar en la posición `i`, el siguiente elemento pasa a ocupar `i`; por eso NO se hace `i++` en ese caso. La prueba "Elimina todos los 3 consecutivos" lo demuestra y es el mismo patrón que usará `Ascensor::entregarPersonas`.
5. **Validaciones.** Ningún método lee ni escribe fuera del arreglo; lo comprobé con las pruebas de límites y el verificador de memoria.

## Ejercicios para practicar solo (modificación en vivo)

- Cambia `contarFila` para que se detenga en el primer -1 (la fila está compactada). ¿Da el mismo resultado?
- Haz que `agregarEnFila` rechace el número -1.
- Agrega a la prueba un caso que saque a la persona de la posición 1 (la del medio) de un piso.
