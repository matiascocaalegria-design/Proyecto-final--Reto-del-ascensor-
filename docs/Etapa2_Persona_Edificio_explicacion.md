# Etapa 2: Persona.h y Edificio.h

Estado: compilado y probado el 9/12/2026 con g++ 13 en Linux (`-std=c++11 -Wall -Wextra -pedantic`, sin advertencias) y con verificador de memoria (AddressSanitizer + UBSan), sin errores. Resultado: **35 correctas, 0 fallidas**. La prueba de la etapa 1 sigue en 31/31. **Todavía no está probado en tu compilador de Windows.**

Compilar y ejecutar desde la carpeta `RetoDelAscensor`:

```text
g++ -std=c++11 -Wall -o prueba2 pruebas/prueba_persona_edificio.cpp
prueba2.exe   (Windows)   o   ./prueba2   (Linux/Mac)
```

Nota: la lista de personas generadas con `srand(1)` saldrá distinta en Windows, porque `rand()` no da la misma secuencia en todos los compiladores. Las verificaciones no dependen de eso y deben salir igual: `Resultado: 35 correctas, 0 fallidas`.

## Persona.h (clase NUEVA)

| Método | Qué hace |
|---|---|
| `Persona()` | Objeto vacío: id, origen, destino y estado en -1. Hace falta porque `Persona personas[100]` crea 100 objetos al crear el Edificio. |
| `Persona(int numeroId, int origen, int destino)` | Persona real, empieza en estado 0 (esperando). |
| `getId`, `getOrigen`, `getDestino`, `getEstado` | Getters, mismo estilo que `getTamano()`. |
| `cambiarEstado(int nuevoEstado)` | Solo acepta 0→1 y 1→2. Cualquier otro cambio se ignora. |
| `estaEsperando`, `estaDentro`, `estaEntregada` | Consultas de estado. |

### Decisiones que tomé (la Guía no las fijaba)

1. **Estado -1 para el objeto vacío.** La Guía decía "objeto vacío" sin dar el valor. Si usaba 0, una posición sin usar parecería "esperando". Con -1 no se confunde con nadie. `contarPendientes` igual solo recorre hasta `cantidadPersonas`.
2. **El parámetro se llama `numeroId` y no `id`.** Si se llamara igual que el atributo, habría que escribir `this->id = id`, y `this` no aparece en el material del docente.
3. **`cambiarEstado` controla las transiciones él mismo.** Era una de las decisiones abiertas. Así una persona entregada nunca vuelve a participar, aunque otro método se equivoque. Si prefieres que lo controle quien llama, se cambia aquí.

## Edificio.h (clase NUEVA)

| Método | Qué hace |
|---|---|
| `Edificio()` | Llama a `reiniciar()`. |
| `reiniciar()` | pisos = PISOS, cantidad = 0, vacía los 100 objetos Persona y pone la matriz en -1 con `inicializar` (Etapa 1). |
| `agregarPersona(origen, destino)` | **Extra que permitía la Guía** (creación controlada para pruebas). Valida espacio y pisos; ID = cantidadPersonas; primero lo pone en la fila (`agregarEnFila`) y **solo si entró** crea el objeto y aumenta la cantidad. Así no quedan IDs huérfanos. Retorna true/false. |
| `generarPersona()` | Origen/destino con `rand() % pisos` y `while` hasta que sean distintos (código de la Guía); luego reutiliza `agregarPersona`. |
| `generarPersonas(cantidad)` | `for` que llama a `generarPersona()`. |
| `obtenerPersona(id)` | **Punteros:** devuelve `&personas[id]` o `nullptr` si el ID no existe. |
| `getCantidadPersonas`, `getPisos` | Getters. |
| `obtenerPersonaEsperando(piso, posicion)` | Reutiliza `Matriz::obtener`. |
| `eliminarPersonaEsperando(piso, posicion)` | Reutiliza `Matriz::eliminarEnFila`. |
| `contarEsperando(piso)` | Reutiliza `Matriz::contarFila`. |
| `contarPendientes(i)` | **Recursivo**, el de la Guía, con una protección para índices inválidos. |

`srand(time(0))` **no** está en Edificio: según la Guía, se llama una sola vez al iniciar el programa (lo pondremos en main). La prueba usa `srand(1)` para que sea repetible.

## Ideas clave para la defensa

1. **Fuente única.** Cada persona existe una sola vez, en `personas[]`. La matriz (y luego el Vector del ascensor) solo guarda su número de ID. Por eso el ID es igual a la posición: `personas[id]`.
2. **Puntero vs. copia.** `Persona* p = e.obtenerPersona(1); p->cambiarEstado(1);` cambia la persona **original** dentro del Edificio. Si se hiciera una copia (`Persona x = ...`), el cambio se perdería. La prueba "Cambiar estado por puntero cambia la persona original" lo demuestra.
3. **nullptr.** Si el ID no existe se devuelve `nullptr`, y siempre se comprueba `p != nullptr` antes de usar `p->`.
4. **Recursión de `contarPendientes`.**
   - Caso base: `i == cantidadPersonas` → 0.
   - Caso recursivo: si `personas[i]` no está entregada, suma 1 y llama con `i + 1`; si está entregada, solo llama con `i + 1`.
   - Traza con estados [2,0,2,1,0]: 0 + (1 + (0 + (1 + (1 + 0)))) = 3.
5. **Orden en `agregarPersona`:** primero se intenta la fila y después se crea el objeto. Si fuera al revés y la fila estuviera llena, habría una persona creada que no está en ningún lado.

## Ejercicios para practicar solo

- Escribe `contarEntregadas(int i)` recursivo, copiando la forma de `contarPendientes`.
- Haz que `generarPersona()` nunca genere personas con destino al piso 0. Pista: dentro del `while`.
- En la prueba, cambia `srand(1)` por `srand(2)` y comprueba que todas las verificaciones siguen saliendo OK.
