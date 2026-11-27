#include "opengl.h"
#include "globales.h"
#include "ventana.h"
#include "texto.h"
#include "control.h"

/*
 * DEMOSTRACIONES DEL TEOREMA DE PITAGORAS - version 3D con FreeType
 *   Ventana: panel con el nombre y 3 botones (izquierda) + demostracion de 625 x 625 (derecha)
 *   Botones: Zhou Bi | Bhaskara | Garfield
 *   Las demostraciones avanzan solas, en orden, y luego se repiten.
 *
 *   - Todos los textos se dibujan con FreeType (fuentes Arial de la carpeta "fuentes").
 *   - Los triangulos son prismas 3D de 100 px de profundidad, iluminados por una luz
 *     direccional que viene del frente y un poco de arriba: posicion (0, 1, 1, 0).
 *   - La camara se mece con un seno (gluLookAt) para que se aprecie la profundidad.
 *   - Debajo de la demostracion, un carrusel de circulos indica el paso actual.
 *
 * MODULOS:
 *   opengl.h     librerias de OpenGL/GLUT
 *   globales     constantes, colores, linea de tiempo y variables compartidas
 *   animacion    tramo, suave, mezcla (movimiento en el tiempo)
 *   ventana      luz, zonas 2D/3D, camara que se mece
 *   texto        FreeType: letras como texturas, parrafos y formulas
 *   figuras      triangulos 3D (prismas), marcas, contornos, circulos
 *   zhoubi / bhaskara / garfield   las 3 demostraciones
 *   panel        nombre, historia, botones y carrusel de pasos
 *   control      pasos, display_cb, teclado, mouse y temporizador
 *   main         ventana de GLUT y bucle principal
 *
 * Opciones del proyecto en ZinjaI:
 *   Cabeceras:   freetype_lib/include
 *   Bibliotecas: freetype_lib/lib  ->  freetype, freeglut, glu32, opengl32
 *   Junto al .exe: freetype6.dll, zlib1.dll y la carpeta "fuentes" con los .ttf
 *
 * DEMOSTRACION 1: ZHOU BI (por reordenamiento, 6 pasos)
 *   1: triangulo rectangulo        2: formula a^2 + b^2 = c^2
 *   3: cuadrado de lado a + b      4: 4 copias -> hueco central c^2
 *   5: reordenamos los triangulos  6: el hueco ahora es a^2 + b^2
 *
 * DEMOSTRACION 2: BHASKARA (5 pasos)  con a = 3, b = 4, c = 5
 *   1: triangulo rectangulo        2: cuatro triangulos iguales (0, 90, 180, 270 grados)
 *   3: cuadrado grande de lado c con un hueco de lado (b - a)
 *   4: area de dos formas:  c^2 = 2ab + (b - a)^2
 *   5: simplificamos:       c^2 = a^2 + b^2
 *
 * DEMOSTRACION 3: GARFIELD (del trapecio, 9 pasos)  con a = 2, b = 3
 *   1: triangulo rectangulo        2: una copia gira 90 grados y se acomoda arriba
 *   3: triangulo morado (lados c)  4: se resalta el trapecio (bases a y b, altura a + b)
 *   5: trapecio = 3 triangulos     6: area del trapecio de dos maneras
 *   7: simplificamos               8: desarrollamos (a + b)^2
 *   9: cancelamos ab y multiplicamos por 2 -> a^2 + b^2 = c^2
 */

void initialize() {
	glutInitDisplayMode (GLUT_RGBA|GLUT_DOUBLE|GLUT_DEPTH);
	glutInitWindowSize (PANEL + 625, 625);
	glutInitWindowPosition (100,100);
	glutCreateWindow ("Demostraciones del Teorema de Pitagoras");
	luz();
	iniciarFreeType();
	glutDisplayFunc (display_cb);
	glutReshapeFunc (reshape_cb);
	glutTimerFunc(1000 / fps, update, 0);
	glutSpecialFunc(special_cb);
	glutMouseFunc(mouse_cb);
	glutPassiveMotionFunc(movimiento_cb);
	glClearColor(0, 0, 0, 1);
	msInicioPaso = glutGet(GLUT_ELAPSED_TIME);
}

int main (int argc, char **argv) {
	glutInit (&argc, argv);
	initialize();
	glutMainLoop();
	return 0;
}
