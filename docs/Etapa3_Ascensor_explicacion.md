# Etapa 3: Ascensor.h

Estado: compilado y probado el 9/12/2026 con g++ 13 en Linux (`-std=c++11 -Wall -Wextra -pedantic`, sin advertencias) y con verificador de memoria (AddressSanitizer + UBSan), sin errores. Resultado: **33 correctas, 0 fallidas**. Las pruebas anteriores siguen en 31/31 y 35/35. **Todavía no está probado en tu compilador de Windows.**

```text
g++ -std=c++11 -Wall -o prueba3 pruebas/prueba_ascensor.cpp
prueba3.exe   (Windows)   o   ./prueba3   (Linux/Mac)
```

## Ascensor.h (clase NUEVA)

Atributos privados (los de la Guía): `pisoActual`, `pisoObjetivo`, `capacidad`, `Vector pasajeros` (IDs), `movimiento`, `tiempoMovimiento`.

| Método | Qué hace | Reutiliza |
|---|---|---|
| `Ascensor()` / `reiniciar()` | Piso 0, detenido, vacío, capacidad = CAPACIDAD | `Vector::vaciar` |
| `subir()` / `bajar()` | Solo si está detenido y el piso destino existe. Fija el objetivo y empieza a moverse. | |
| `actualizarMovimiento(float tiempo)` | Suma el tiempo del frame. Al llegar a VELOCIDAD (0,5 s) cambia de piso, se detiene y retorna **true solo en ese momento**. | |
| `estaLleno`, `estaVacio`, `estaEnMovimiento` | Consultas | `Vector::getTamano` |
| `getPisoActual`, `getPisoObjetivo`, `getCantidadPasajeros`, `getTiempoMovimiento` | Getters de la Guía | |
| `getCapacidad()` | **Agregado por mí** (getter simple, útil para la interfaz). | |
| `obtenerPasajero(posicion)` | ID del pasajero o -1 | `Vector::obtener` |
| `entregarPersonas(Edificio &e)` | Baja a quienes van al piso actual; retorna cuántos. | `obtenerPersona` (puntero), `cambiarEstado`, `Vector::eliminarPos` |
| `recogerPersonas(Edificio &e)` | Sube al primero de la fila mientras haya lugar. | `contarEsperando`, `obtenerPersonaEsperando`, `Vector::agregar`, `eliminarPersonaEsperando` |

### Decisiones que tomé

1. **Registro inválido en la recogida → se detiene (`return`).** Era un punto abierto. Si el primero de la fila no existe o no está esperando, el ciclo terminaría sin avanzar nunca; detenerse es lo más simple de explicar. En una partida normal no ocurre; la prueba "Registro inválido" lo fuerza a propósito.
2. **Registro inválido en la entrega → se salta (`i++`).** Así el `while` siempre termina.
3. **Ambos métodos no hacen nada si el ascensor está en movimiento**, aunque Juego ya no debería llamarlos en ese caso. Es una protección más.
4. **Al llegar, `tiempoMovimiento` vuelve a 0.** El tiempo "sobrante" de un frame no se guarda aquí: según la Guía, eso lo coordinará `Juego::actualizar(dt)` (siguiente etapa).

## Ideas clave para la defensa

1. **Paso por referencia `Edificio &e`.** El ascensor trabaja sobre el edificio ORIGINAL. Sin `&` se copiaría el edificio entero (más de 40 KB) y los cambios se perderían.
2. **Entregar sin saltarse a nadie.** Con pasajeros [A, B] que van al mismo piso: se elimina A en `i = 0`, B se desplaza a la posición 0 y como `i` no aumenta, B también se revisa. Es la prueba "Dos pasajeros consecutivos con el mismo destino".
3. **Primero entregar, después recoger.** Así el lugar que se libera sirve para subir gente en el mismo piso (prueba del piso 1 con el ascensor lleno).
4. **FIFO.** Siempre se recoge la posición 0 de la fila; al quitarla, la Matriz desplaza al resto.
5. **Movimiento por tiempo.** `subir()` solo *empieza* el viaje; el piso cambia cuando `actualizarMovimiento` acumula 0,5 s. Con frames de 1/60 s tarda unos 30 frames. La interfaz podrá dibujar la cabina entre pisos con `getTiempoMovimiento() / VELOCIDAD`.

## Ejercicios para practicar solo

- Cambia la capacidad a 4 en `Configuracion.h` y ajusta la prueba de capacidad.
- Haz que `recogerPersonas` no suba a nadie cuyo destino sea el piso 0.
- Cambia el criterio FIFO: recoger primero a quien tenga el destino más cercano al piso actual (un recorrido de la fila buscando el mínimo de la distancia).
