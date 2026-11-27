El proyecto requiere configuración previa en ZinjaI para asegurar que FreeType se implemente correctamente.

# 1. Añadir archivos fuentes
Al abrir el proyecto, haz anticlic en el árbol de archivos sobre el folder Fuentes. Elige todos los archivos .cpp que muestre el popup.

<img width="348" height="186" alt="image" src="https://github.com/user-attachments/assets/18787cf3-2773-43b9-9ec7-aaa0bde539ac" />

<img width="678" height="457" alt="image" src="https://github.com/user-attachments/assets/2a883b7a-7813-46ed-ab4d-ceccccef30ac" />

# 2. Añadir archivos cabecera
Acto seguido, haz anticlic en folder Cabeceras y elige la misma opción. Esta vez, elige todos los archivos .h mostrados

<img width="858" height="525" alt="image" src="https://github.com/user-attachments/assets/66a4c7a3-ac20-4e82-9dfb-7ed13b826695" />


# 3. Añadir directorio de cabeceras
A lado de el botón rojo para detener la ejecución, abre las opciones presionando el folder con un botón de play pequeño.
Abre la pestaña "Compilación" y edita "Directorios adicionales para buscar cabeceras" para que sea: `${MINGW_DIR}\OpenGl\include; freetype_lib/include`

<img width="469" height="512" alt="image" src="https://github.com/user-attachments/assets/b2dd064f-450c-4e88-a04a-5f8a6e791d0b" />

# 4. Añadir directorio de bibliotecas
En la misma ventana, abre la pestaña "Enlazado" y edita "Directorios adicionales para buscar bibliotecas" para que sea: `${MINGW_DIR}\OpenGl\lib; freetype_lib/lib`

<img width="472" height="472" alt="image" src="https://github.com/user-attachments/assets/b7ab9811-0816-45d4-bd40-065bea98a54b" />

# 5. Elegir bibliotecas a enlazar
Finalmente, en la misma pestaña, edita "Bibliotecas a enlazar" para que sea: `freeglut_static, glu32, opengl32, winmm, gdi32, freetype, freeglut`

<img width="468" height="475" alt="image" src="https://github.com/user-attachments/assets/255ffd43-59be-455f-b04b-41704db0e0c2" />
