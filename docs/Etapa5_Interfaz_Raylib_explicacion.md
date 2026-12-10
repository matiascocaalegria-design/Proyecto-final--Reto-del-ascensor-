# Etapa 5: Interfaz gráfica con Raylib (main.cpp + Interfaz.h)

## Qué comprobé y qué no

- **Probado aquí, en Linux:** compilé `main.cpp` con g++ 13 (`-Wall -Wextra -pedantic`, sin advertencias) contra **raylib 6.x**. Ejecuté la ventana en una pantalla virtual y la manejé con teclado y ratón simulados: menú → instrucciones → Esc → Jugar → flechas → botones SUBIR/BAJAR → Esc al menú → partida completa → descuentos → resultados → "Otra vez" y "Menú" → Esc en el menú cierra el programa. Todo respondió bien. Las capturas están en `docs/capturas/`.
- **No probado:** tu Windows con VS Code. Las rutas de abajo son las del instalador oficial de raylib (`C:\raylib\...`); si tu instalación quedó en otra carpeta, hay que cambiarlas.
- Uso solo funciones básicas de Raylib (las de la Guía, más `TextFormat`, `MeasureText`, `Fade`, `DrawRectangleRec`, `DrawRectangleLinesEx`, `CheckCollisionPointRec`, `GetMousePosition`, `IsMouseButtonPressed`, `SetExitKey`), que existen en raylib 5.x y 6.x.

## 1. Instalar Raylib en Windows (una sola vez)

1. Descarga el **instalador de Windows** desde la página oficial: https://raysan5.itch.io/raylib (botón *Download*, puedes poner 0 $).
2. Instálalo en la carpeta que propone: **`C:\raylib`**. Trae el compilador (w64devkit, con g++) y la librería ya compilada.
3. Comprueba que existan:
   - `C:\raylib\w64devkit\bin\g++.exe`
   - `C:\raylib\raylib\src\raylib.h` y `C:\raylib\raylib\src\libraylib.a`

## 2. Compilar y ejecutar desde VS Code

1. En VS Code: **Archivo → Abrir carpeta…** y elige la carpeta `RetoDelAscensor` (la que tiene `main.cpp`).
2. Ya viene el archivo `.vscode/tasks.json`. Pulsa **Ctrl + Shift + B** → compila y crea `RetoDelAscensor.exe`.
3. Para ejecutar: **Terminal → Ejecutar tarea… → "Ejecutar Reto del Ascensor"**, o doble clic en `RetoDelAscensor.exe`.
4. Las pruebas de consola: **Terminal → Ejecutar tarea… → "Compilar y ejecutar pruebas de consola"**. Deben salir 31, 35, 33 y 36 correctas.

Comando equivalente, por si lo quieres escribir a mano en la terminal:

```text
C:\raylib\w64devkit\bin\g++.exe main.cpp -o RetoDelAscensor.exe -std=c++11 -Wall -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
```

- `-I` = dónde está `raylib.h` · `-L` = dónde está `libraylib.a`
- `-lraylib -lopengl32 -lgdi32 -lwinmm` = raylib y las librerías de Windows que necesita (gráficos, ventanas, tiempo).

## 3. Archivos nuevos

| Archivo | Qué contiene |
|---|---|
| `main.cpp` | `srand(time(0))` una vez, abre la ventana, crea `Juego juego;` y repite: entrada → `juego.actualizar(dt)` → dibujo. |
| `Interfaz.h` | Todo lo gráfico: medidas, botones, `procesarEntrada()` y las funciones `dibujar...()`. **No tiene reglas del juego**: solo llama a métodos públicos de `Juego`. |
| `.vscode/tasks.json` | Tareas de VS Code para compilar, ejecutar y correr las pruebas. |

Separé la interfaz en `Interfaz.h` en vez de dejar todo en `main.cpp` (la Guía proponía solo `main.cpp`). Así `main.cpp` queda corto y se ve claro el ciclo del juego, y cada pantalla es una función que se puede cambiar sin tocar las demás.

## 4. Pantallas y controles

| Pantalla | Cuándo | Controles |
|---|---|---|
| Menú | `estadoJuego == 0` | Jugar (Enter), Instrucciones (I), Salir (Esc) — con ratón o teclado |
| Instrucciones | `estadoJuego == 0` y `verInstrucciones == true` | Volver (Esc / Enter) |
| Partida | `estadoJuego == 1` | Flechas ↑ ↓ o botones SUBIR / BAJAR; Esc abandona y vuelve al menú |
| Descuentos | `estadoJuego == 2` | Ninguno: se muestran los -5 uno por uno |
| Resultados | `estadoJuego == 3` | Otra vez (Enter), Menú (Esc) |

Lo que se ve en la partida:

- 5 pisos (P0 abajo). La cabina se dibuja **entre dos pisos** mientras se mueve, usando `getProgresoMovimiento()` (0 a 1).
- Cada persona es un círculo con **el número de su piso destino**: verde si va hacia arriba, naranja si va hacia abajo.
- Dentro de la cabina se ven los pasajeros y una **marca roja** a la izquierda de los pisos a los que van.
- Si en un piso hay más de 9 personas se dibujan 9 y un texto **"+N"** con las que faltan (no se pierde el dato: el panel también muestra el total esperando).
- Panel derecho: tiempo (rojo en los últimos 5 s), puntaje, entregadas, ocupación `n / 3`, esperando y piso actual.

## 5. Decisiones que tomé (todas se pueden cambiar)

1. **Pantalla de instrucciones = variable `verInstrucciones` en main**, no un estado 4 de Juego. Es algo solo visual; así `Juego` sigue siendo solo lógica.
2. **Esc:** en el menú cierra el programa; en instrucciones y resultados vuelve al menú; en la partida **abandona sin confirmar** y vuelve al menú. Con `SetExitKey(KEY_NULL)` Raylib ya no cierra la ventana por su cuenta al pulsar Esc.
3. **`dt` limitado a 0,1 s.** En Windows, si arrastras la ventana el programa se congela; al soltarla `GetFrameTime()` traería varios segundos de golpe. Con el límite, el reloj del juego no "salta".
4. **Textos sin tildes** ("Penalizacion", "Menu"), porque la fuente por defecto de Raylib no trae esas letras.
5. Colores y estilo simples con figuras (sin imágenes). Se puede mejorar después sin tocar la lógica.

## 6. Ideas clave para la defensa

- **Ciclo del juego (game loop):** cada frame hace 3 cosas en orden: leer entrada, actualizar lógica con `dt`, dibujar. Raylib repite eso 60 veces por segundo (`SetTargetFPS(60)`).
- **Separación lógica / interfaz:** si el docente pide cambiar una regla, el cambio va en las clases (`Juego`, `Ascensor`, `Edificio`...), no en `Interfaz.h`. La interfaz solo pregunta (`getPuntaje()`, `getDestinoEsperando(piso, c)`) y dibuja.
- **Encapsulamiento:** la interfaz nunca toca `puntaje` ni la Matriz directamente; usa métodos públicos.
- **Recorrido de la matriz en el dibujo:** `dibujarEdificio` recorre cada piso (fila) y cada posición de la cola (columna) para dibujar a las personas: es el mismo recorrido fila/columna del material del docente.

## 7. Ejercicios para practicar

- Cambiar `MAX_VISIBLES` a 5 y ver el "+N".
- Agregar la tecla **W** como alternativa a la flecha arriba (en `procesarEntrada`).
- Mostrar en el panel cuántas personas faltan por aparecer.
- Cambiar el color del tiempo para que se ponga naranja en los últimos 10 s.
