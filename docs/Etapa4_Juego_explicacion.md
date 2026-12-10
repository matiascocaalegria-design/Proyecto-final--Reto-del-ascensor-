# Etapa 4: Juego.h (lógica completa, sin interfaz)

Estado: compilado y probado el 9/12/2026 con g++ 13 en Linux (`-std=c++11 -Wall -Wextra -pedantic`, sin advertencias) y con verificador de memoria (AddressSanitizer + UBSan), sin errores. Resultado: **36 correctas, 0 fallidas**. Las pruebas anteriores siguen en 31/31, 35/35 y 33/33. Además corrí aparte 3.000 partidas con pulsaciones y `dt` aleatorios (incluyendo `dt` = 0 y muy pequeños): todas terminaron, con 12 personas y los descuentos correctos. **Todavía no está probado en tu compilador de Windows.**

```text
g++ -std=c++11 -Wall -o prueba4 pruebas/prueba_juego.cpp
prueba4.exe   (Windows)   o   ./prueba4   (Linux/Mac)
```

Con esto, **toda la lógica del juego está terminada**. Falta la etapa de Raylib (ventana, dibujo, teclas) y un `main.cpp` que llame a `Juego`.

## Cambio en Configuracion.h

Agregué `const float TIEMPO_DESCUENTO = 0.5;`. Es el tiempo que se ve cada aviso -5. La Guía decía "breve y constante" pero no daba el número. Si quieres otro valor, solo se cambia ahí.

## Juego.h (clase NUEVA)

Atributos: los de la Guía (`edificio`, `ascensor`, `puntaje`, `entregadas`, `pendientes`, `penalizacionesAplicadas`, `tiempo`, `tiempoGeneracion`, `tiempoDescuento`, `estadoJuego`).

| Método | Qué hace |
|---|---|
| `Juego()` / `reiniciar()` | Limpia todo y deja el estado 0 (menú). Sirve para el botón "Menú". |
| `iniciar()` | `reiniciar()`, estado 1, aparecen 2 personas y se procesa el piso 0. Sirve para "Jugar" y "Volver a jugar". |
| `subirAscensor()` / `bajarAscensor()` | Solo funcionan en estado 1. |
| `actualizar(dt)` | Se llama en cada frame. En estado 2 avanza los descuentos; en estado 1 avanza la partida (ver abajo). |
| `procesarPiso()` | Primero `entregarPersonas`, suma entregadas y `cantidad * PUNTOS_ENTREGA`; después `recogerPersonas`. |
| `generarPersonas()` | `edificio.generarPersonas(PERSONAS_POR_INTERVALO)`. |
| `sumarPuntos(cantidad)` | Suma puntos. |
| `descontarPuntos()` | Un -5 con el código de la Guía (`if (puntaje < 0) puntaje = 0;`) y cuenta el aviso. |
| `finalizar()` | Solo una vez: tiempo 0, `pendientes = edificio.contarPendientes(0)` (recursivo), estado 2. Si no hay pendientes, estado 3 directo. |
| `actualizarDescuentos(dt)` | Cada 0,5 s aplica un -5; cuando ya se aplicaron todos espera 0,5 s más y pasa a resultados. |
| Consultas para la interfaz | `getPuntaje`, `getEntregadas`, `getPendientes`, `getPenalizacionesAplicadas`, `getTiempo`, `getEstadoJuego`, `getPuntosGanados`, `getPenalizacionTotal`, `getCantidadPersonas`, `getPisoAscensor`, `getPisoObjetivoAscensor`, `ascensorEnMovimiento`, `getProgresoMovimiento`, `getCantidadPasajeros`, `getDestinoPasajero`, `getCantidadEsperando`, `getDestinoEsperando`. La interfaz nunca toca los atributos privados. |

## Cómo funciona `actualizar(dt)` (lo más importante para la defensa)

Un frame puede durar más de lo normal (por ejemplo 0,4 s si la PC se traba). Si solo se restara `dt` de golpe, podrían pasar dos cosas en el mismo frame sin respetar el orden: llegar a un piso después de los 30 s, o saltarse una aparición. Por eso el `dt` se divide en **tramos**:

1. El tramo es el **menor** entre: lo que queda del frame, el tiempo que falta para terminar, lo que falta para la próxima aparición y lo que falta para que el ascensor llegue.
2. Se avanza el reloj ese tramo.
3. Si el tiempo llegó a 0, se llama a `finalizar()` y se sale. **El fin tiene prioridad**: no hay llegada, entrega ni aparición en t = 30.
4. Se avanza el ascensor y, si toca, aparecen personas.
5. Si llegó a un piso o apareció gente, se llama a `procesarPiso()`.
6. Se repite hasta gastar todo el `dt`.

Ejemplo: un solo frame de 20 s a los 5,01 s pasa por 10, 15, 20 y 25 y genera las 8 personas que correspondían (prueba "Un frame de 20 s no pierde apariciones").

### Decisión: qué guarda `tiempoGeneracion`

Mantuve el nombre de la Guía, pero guarda **la marca del reloj en la que toca la próxima aparición** (25, 20, 15, 10, 5), no una cuenta regresiva aparte. Al llegar a 0 o menos ya no aparece nadie.

**Por qué:** si se usaran dos relojes `float` separados, los redondeos de miles de frames podrían hacer que la aparición de "t = 30" se adelante una millonésima y entren 14 personas en lugar de 12. Con un solo reloj (`tiempo`) eso no puede pasar. Además funciona con valores que no sean múltiplos, por ejemplo DURACION 32 e INTERVALO 5 → 7 apariciones.

### Otras decisiones

- **El ascensor queda congelado al terminar.** Si se acaba el tiempo mientras sube, queda entre dos pisos y la persona de adentro cuenta como pendiente. Esto sigue la regla de la Guía: "ya no se procesa ningún movimiento".
- **Fase de descuentos:** con 10 pendientes se ven 10 avisos (a los 0,5; 1,0; … 5,0 s) y a los 5,5 s aparecen los resultados.
- **La pantalla de instrucciones todavía no tiene estado.** Es una decisión de la interfaz y la vemos en la etapa de Raylib.

## Qué demuestran las pruebas

- **Menú:** los controles y el tiempo no hacen nada.
- **Inicio:** 2 personas en t = 0.
- **Apariciones:** a los 4,99 s hay 2 personas; a los 5,01 s hay 4; al final hay 12 y ninguna en t = 30. Lo mismo con frames de 1/60 s.
- **Borde de t = 30:** si la llegada cae exactamente en t = 30, o un frame cruza ese límite, no hay llegada ni entrega.
- **0 entregadas:** 12 avisos y puntaje final 0. Actualizar o finalizar otra vez no repite descuentos.
- **Caso de la Guía (2 entregadas y 10 pendientes):** 20 → 15 → 10 → 5 → 0 → 0 … con los 10 avisos.
- **200 partidas con un "jugador automático"** y `dt` variable:
  - En todo momento: esperando + dentro + entregadas = generadas.
  - Durante la partida: puntaje = entregadas × 10.
  - Nunca hay más de 3 pasajeros.
  - Al final: puntaje = max(0, 10·entregadas − 5·pendientes).
  - El jugador automático sacó entre 105 y 120, así que los 120 puntos sí se pueden alcanzar en algunas partidas.
- **Volver a jugar y Menú:** no quedan restos de la partida anterior.

El "jugador automático" está solo en la prueba; no es parte del juego.

## Ejercicios para practicar (tipo modificación en vivo)

- Cambiar la duración a 45 s y comprobar que aparecen 18 personas.
- Dar +15 por entrega si la persona fue entregada en menos de 10 s (requiere guardar el tiempo de aparición en Persona).
- Condición de victoria: si se entregan todas antes de los 30 s, terminar la partida en ese momento.
- Descontar -10 en lugar de -5 solo por las personas que quedaron **dentro** del ascensor.
