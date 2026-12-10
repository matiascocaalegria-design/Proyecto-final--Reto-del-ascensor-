# Guía paso a paso: instalar, compilar y ejecutar el Reto del Ascensor en Windows

Esta guía coincide con las rutas de `.vscode/tasks.json`:
- compilador: `C:/raylib/w64devkit/bin/g++.exe`
- raylib: `C:/raylib/raylib/src` (ahí deben estar `raylib.h` y `libraylib.a`)

---

## Paso 1. Descargar el instalador de Raylib

1. Abre en el navegador: https://raysan5.itch.io/raylib
2. Pulsa **Download Now**.
3. Te ofrece pagar. Pulsa **"No thanks, just take me to the downloads"** (es gratis).
4. Descarga el archivo **raylib … Windows Installer** (el de Windows, unos 750 MB).

## Paso 2. Instalar Raylib

1. Abre el instalador que descargaste.
2. Si Windows muestra "Windows protegió su PC", pulsa **Más información → Ejecutar de todas formas**.
3. Cuando pregunte la carpeta de instalación, **deja `C:\raylib`**. No la cambies.
4. Termina la instalación.

## Paso 3. Comprobar que quedó bien

Abre el **Explorador de archivos** y verifica que existan estos 3 archivos:

| Archivo | Para qué sirve |
|---|---|
| `C:\raylib\w64devkit\bin\g++.exe` | el compilador de C++ |
| `C:\raylib\raylib\src\raylib.h` | la cabecera de Raylib |
| `C:\raylib\raylib\src\libraylib.a` | la librería de Raylib ya compilada |

Si alguno **no** está, ve a "Problemas frecuentes" (punto A) antes de seguir.

## Paso 4. Descargar y descomprimir el proyecto

1. Descarga `RetoDelAscensor.zip` desde el hilo del proyecto.
2. Clic derecho sobre el zip → **Extraer todo…** → elige, por ejemplo, `Documentos`.
3. Debe quedar una carpeta `RetoDelAscensor` con `main.cpp`, los `.h`, las carpetas `pruebas`, `docs` y `.vscode`.
   - La carpeta `.vscode` puede estar oculta en el Explorador. Es normal. VS Code sí la ve.
   - Importante: abre **esa** carpeta (la que tiene `main.cpp` directamente adentro), no la carpeta de afuera.

## Paso 5. Abrir el proyecto en VS Code

1. Abre VS Code.
2. Menú **Archivo → Abrir carpeta…** (File → Open Folder…).
3. Elige la carpeta `RetoDelAscensor` y pulsa **Seleccionar carpeta**.
4. Si pregunta "¿Confía en los autores de los archivos de esta carpeta?", pulsa **Sí, confío**. (Si no, VS Code no deja ejecutar las tareas.)
5. A la izquierda debes ver `main.cpp`, `Juego.h`, etc.

## Paso 6. Compilar el juego

1. Pulsa **Ctrl + Shift + B**.
2. Abajo se abre la **Terminal**. Espera unos segundos.
3. Si no aparece ningún mensaje de error, aparece el archivo **`RetoDelAscensor.exe`** en la lista de archivos de la izquierda.

## Paso 7. Ejecutar el juego

Cualquiera de estas dos formas:

- Menú **Terminal → Ejecutar tarea…** (Run Task…) → **Ejecutar Reto del Ascensor**.
- O doble clic en `RetoDelAscensor.exe` en el Explorador de Windows.

Se abre la ventana con el menú. Controles: **Enter** jugar, **I** instrucciones, **flechas ↑ ↓** mover el ascensor, **Esc** volver/salir.

## Paso 8. Ejecutar las pruebas de consola (opcional, recomendado)

1. Menú **Terminal → Ejecutar tarea… → Compilar y ejecutar pruebas de consola**.
2. En la terminal deben aparecer 4 líneas finales:
   - `Resultado: 31 correctas, 0 fallidas`
   - `Resultado: 35 correctas, 0 fallidas`
   - `Resultado: 33 correctas, 0 fallidas`
   - `Resultado: 36 correctas, 0 fallidas`

Si ves algún `FALLO`, cópiame toda la salida.

---

## Problemas frecuentes

**A. No existe alguno de los archivos del Paso 3**
- Busca en el Explorador, dentro de `C:\raylib`, los archivos `g++.exe` y `libraylib.a` y anota en qué carpeta están.
- Abre `.vscode/tasks.json` en VS Code y cambia las rutas `C:/raylib/w64devkit/bin/g++.exe` y `C:/raylib/raylib/src` por las tuyas (usa `/` en vez de `\`). Son 2 rutas en la tarea "Compilar Reto del Ascensor" y 4 veces la del compilador en la tarea de pruebas.
- Guarda con **Ctrl + S** y vuelve a compilar.

**B. `"C:/raylib/w64devkit/bin/g++.exe" no se reconoce…` o `The term ... is not recognized`**
El compilador no está en esa ruta. Ver punto A.

**C. `fatal error: raylib.h: No such file or directory`**
La ruta después de `-I` no es la carpeta donde está `raylib.h`. Ver punto A.

**D. `cannot find -lraylib`**
La ruta después de `-L` no es la carpeta donde está `libraylib.a`. Ver punto A.

**E. `undefined reference to ...` (muchas líneas)**
Falta alguna librería al final del comando. Revisa que en `tasks.json` estén: `-lraylib`, `-lopengl32`, `-lgdi32`, `-lwinmm`.

**F. `Permission denied` al compilar**
El juego todavía está abierto. Ciérralo y vuelve a pulsar Ctrl + Shift + B.

**G. El antivirus borra o bloquea `RetoDelAscensor.exe`**
Pasa a veces con programas recién compilados. Permite el archivo en el antivirus o agrega la carpeta del proyecto como excepción.

**H. Ctrl + Shift + B no hace nada o pide elegir una tarea**
Comprueba que abriste la carpeta correcta (la que tiene `.vscode` y `main.cpp`). Si te pide elegir, elige **Compilar Reto del Ascensor**.

**I. La ventana se abre y se cierra sola**
Ejecuta desde VS Code (Paso 7, primera forma) para ver el mensaje en la terminal, y cópiamelo.

Para cualquier otro error: copia **todo** el texto de la terminal y pégalo en el hilo.
