# Reto del Ascensor

Proyecto final de **Programación I** (C++) · Docente: Ing. Ronald López

Estudiante: **[Matias Coca]** · Carrera: **[Ingenieria en IA]** · Fecha: **[14/12/2026]**

Juego 2D con interfaz gráfica hecho en C++ con **Raylib**. El jugador maneja un ascensor en un edificio de 5 pisos y tiene 30 segundos para llevar a cada persona a su piso de destino.

![Pantallas del juego](docs/capturas/todas_las_pantallas.png)

## Reglas del juego

- El edificio tiene 5 pisos (0 a 4). El ascensor empieza en el piso 0 y lleva como máximo **3 personas**.
- Al iniciar aparecen 2 personas y luego **2 personas nuevas cada 5 segundos** (12 en total).
- Al llegar a un piso, primero **bajan** las personas que tienen ese destino y después **suben** las que esperan, mientras haya espacio.
- Cada persona entregada suma **+10 puntos**.
- Al terminar los 30 segundos, cada persona que no llegó a su destino (esperando o dentro del ascensor) descuenta **−5 puntos**. El puntaje nunca baja de 0.

## Controles

| Acción | Teclado | Ratón |
|---|---|---|
| Subir un piso | Flecha ARRIBA | botón SUBIR |
| Bajar un piso | Flecha ABAJO | botón BAJAR |
| Jugar / Otra vez | Enter | botón |
| Instrucciones | I | botón |
| Volver al menú / Salir | Esc | botón |

## Conceptos de Programación I aplicados

| Concepto | Dónde |
|---|---|
| Programación orientada a objetos (clases, atributos privados, métodos públicos) | `Vector`, `Matriz`, `Persona`, `Edificio`, `Ascensor`, `Juego` |
| Clases del docente (reutilizadas y adaptadas) | `Vector.h`, `Matriz.h` (cada método está marcado como ORIGINAL, ADAPTADO o NUEVO) |
| Composición de objetos | `Juego` contiene un `Edificio` y un `Ascensor`; `Edificio` contiene `Persona` |
| Recursividad | `Edificio::contarPendientes` (cuenta las personas pendientes al final) |
| Punteros | `Edificio::obtenerPersona` devuelve `Persona*`; `Ascensor` lo usa con `->` para recoger y entregar |
| Números aleatorios | aparición de personas con `rand()` y `srand(time(0))` |

La explicación detallada de cada etapa está en la carpeta [`docs/`](docs/).

## Estructura del proyecto

```text
RetoDelAscensor/
├── main.cpp              ventana de Raylib y ciclo principal (entrada → lógica → dibujo)
├── Configuracion.h       constantes del juego (pisos, duración, capacidad, puntos)
├── Vector.h              clase Vector (del material del docente)
├── Matriz.h              clase Matriz (del material del docente)
├── Persona.h             una persona: origen, destino y estado
├── Edificio.h            personas del edificio y quién espera en cada piso
├── Ascensor.h            movimiento, pasajeros, recoger y entregar
├── Juego.h               reglas, tiempo, puntaje y estados del juego
├── Interfaz.h            dibujo de pantallas y lectura de teclado/ratón
├── pruebas/              4 programas de consola que prueban cada clase
├── docs/                 explicación por etapas, guía de instalación y capturas
└── .vscode/tasks.json    tareas para compilar y ejecutar en VS Code
```

## Cómo compilar y ejecutar (Windows)

Requisito: Raylib instalado en `C:\raylib` con el instalador oficial (https://raysan5.itch.io/raylib). Trae el compilador g++ (w64devkit). Guía completa: [`docs/Guia_instalacion_Windows_paso_a_paso.md`](docs/Guia_instalacion_Windows_paso_a_paso.md).

**Con VS Code:** abrir la carpeta del proyecto y pulsar **Ctrl + Shift + B**. Se crea `RetoDelAscensor.exe`.

**A mano, en una terminal dentro de la carpeta:**

```text
C:\raylib\w64devkit\bin\g++.exe main.cpp -o RetoDelAscensor.exe -std=c++11 -Wall -IC:/raylib/raylib/src -LC:/raylib/raylib/src -lraylib -lopengl32 -lgdi32 -lwinmm
RetoDelAscensor.exe
```

## Pruebas de consola

No necesitan Raylib. En VS Code: **Terminal → Ejecutar tarea… → "Compilar y ejecutar pruebas de consola"**. O a mano, por ejemplo:

```text
C:\raylib\w64devkit\bin\g++.exe -std=c++11 -Wall -o p4.exe pruebas/prueba_juego.cpp
p4.exe
```

| Archivo | Qué prueba |
|---|---|
| `prueba_vector_matriz.cpp` | clases `Vector` y `Matriz` |
| `prueba_persona_edificio.cpp` | `Persona` y `Edificio` |
| `prueba_ascensor.cpp` | `Ascensor` |
| `prueba_juego.cpp` | reglas completas de `Juego` (tiempo, apariciones, puntaje y descuentos) |
