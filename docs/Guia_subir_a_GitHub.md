# Guía paso a paso: subir el Reto del Ascensor a GitHub

Usaremos **GitHub Desktop** (un programa con botones, sin comandos). Respeta el archivo `.gitignore`, así que los `.exe` **no** se suben solos.

---

## Paso 0. Actualizar tu carpeta con los archivos nuevos

1. Descarga el nuevo `RetoDelAscensor.zip` del hilo.
2. Copia a tu carpeta `RetoDelAscensor` (la que ya compilaste) estos 3 archivos del zip:
   - `README.md`
   - `.gitignore` (puede verse oculto o sin nombre; en el Explorador activa **Vista → Mostrar → Elementos ocultos**)
   - `docs/Guia_subir_a_GitHub.md`
3. Abre `README.md` en VS Code y reemplaza `[Nombre completo]`, `[Carrera]` y `[dd/mm/2026]` con tus datos. Guarda (Ctrl + S).
   - Para verlo bonito en VS Code: clic derecho sobre la pestaña → **Abrir vista previa** (o Ctrl + Shift + V).

## Paso 1. Crear la cuenta (si no la tienes)

Ya tienes cuenta: `matddrchll-bit`. Entra a https://github.com e inicia sesión.

## Paso 2. Instalar GitHub Desktop

1. Abre https://desktop.github.com y pulsa **Download for Windows**.
2. Instálalo y ábrelo.
3. Pulsa **Sign in to GitHub.com**. Se abre el navegador: pulsa **Authorize desktop**.
4. Si pregunta nombre y correo para Git, deja los que propone y pulsa **Finish**.

## Paso 3. Convertir tu carpeta en un repositorio

1. En GitHub Desktop: menú **File → Add local repository…**
2. Pulsa **Choose…** y elige tu carpeta `RetoDelAscensor` (la que tiene `main.cpp` directamente adentro).
3. Saldrá un aviso: *"This directory does not appear to be a Git repository"*. Pulsa el enlace azul **create a repository**.
4. En la ventana que se abre:
   - **Name:** `RetoDelAscensor`
   - **Git ignore:** deja **None** (ya tenemos el nuestro).
   - **License:** None.
   - **Initialize this repository with a README:** **desmarcado** (ya tenemos el nuestro).
5. Pulsa **Create repository**.

## Paso 4. Revisar que no se suban los .exe

1. A la izquierda, pestaña **Changes** (o **History** si ya hizo el primer guardado): mira la lista de archivos.
2. Deben aparecer `main.cpp`, los `.h`, `README.md`, `.gitignore`, `.vscode/tasks.json`, `pruebas/…` y `docs/…`.
3. **No** deben aparecer `RetoDelAscensor.exe`, `p1.exe`, `p2.exe`, etc. Si aparecen, avísame antes de seguir.

## Paso 5. Primer commit (guardar una versión)

Si GitHub Desktop ya hizo un "Initial commit" automático, salta al Paso 6.

1. Abajo a la izquierda, en **Summary** escribe: `Proyecto final: Reto del Ascensor`
2. Pulsa **Commit to main**.

## Paso 6. Publicar en GitHub

1. Arriba pulsa **Publish repository**.
2. **Desmarca** *Keep this code private* si el docente debe verlo sin invitación (recomendado para la entrega).
3. Pulsa **Publish repository**.

## Paso 7. Comprobar en la web

1. Menú **Repository → View on GitHub**.
2. Debe abrirse `https://github.com/matddrchll-bit/RetoDelAscensor`, con el README y la imagen de las pantallas abajo de la lista de archivos.
3. Ese enlace es el que entregas al docente.

---

## Si después cambias algo

1. Edita y guarda en VS Code.
2. En GitHub Desktop aparecen los cambios: escribe un resumen (por ejemplo `Corrijo texto del menu`) → **Commit to main** → **Push origin**.

## Problemas frecuentes

- **No veo el `.gitignore`:** activa "Elementos ocultos" en el Explorador. En VS Code sí se ve siempre.
- **Aparecen los .exe en Changes:** el `.gitignore` no quedó en la carpeta correcta. Debe estar junto a `main.cpp`.
- **"Publish repository" no aparece:** ya está publicado; usa **Push origin**.

---

# Opción B: desde la web de GitHub (sin instalar nada)

1. Extrae el zip nuevo en una carpeta aparte (así no trae ningún `.exe`) y completa tus datos en `README.md`.
2. En github.com: botón **+** (arriba a la derecha) → **New repository**.
3. **Repository name:** `RetoDelAscensor` · **Public** · deja **sin marcar** "Add a README", **.gitignore: None**, **License: None** → **Create repository**.
4. En la página vacía, pulsa el enlace **uploading an existing file**.
5. Abre la carpeta extraída, selecciona **todo lo de adentro** (Ctrl + A) y arrástralo a la página. Las carpetas `docs` y `pruebas` se suben con su contenido.
6. Abajo, en **Commit changes**, escribe `Proyecto final: Reto del Ascensor` → **Commit changes**.
7. Revisa la lista. Los archivos que empiezan con punto (`.gitignore` y `.vscode`) a veces no se suben al arrastrar. Si faltan:
   - **Add file → Create new file**, nombre `.gitignore`, pega el contenido del archivo (ábrelo en VS Code) → **Commit changes**.
   - **Add file → Create new file**, nombre `.vscode/tasks.json` (al escribir la `/` se crea la carpeta), pega el contenido → **Commit changes**.
