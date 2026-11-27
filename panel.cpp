#include "opengl.h"
#include "globales.h"
#include "ventana.h"
#include "figuras.h"
#include "texto.h"
#include "panel.h"

const char* NOMBRES[3] = {"ZHOU BI", "BHASKARA", "GARFIELD"};
const char* BOTONES[3] = {"Zhou Bi", "Bhaskara", "Garfield"};

// informacion de cada demostracion (se muestra debajo del nombre)
const char* ORIGEN[3] = {
	"Zhou Bi Suan Jing (China, aprox. 500 a. C.)",
	"Bhaskara II (India, siglo XII)",
	"James Garfield (EE. UU., 1876)"
};
const char* HISTORIA[3] = {
	"Texto astronómico chino que incluye el diagrama Xian Tu, usado para medir distancias celestes.",
	"Matemático indio que presentó su prueba visual en su libro Lilavati acompañada únicamente "
	"de la palabra \"¡Mira!\".",
	"Descubierta por el vigésimo presidente de Estados Unidos mientras debatía matemáticas en el "
	"Congreso."
};
const char* IDEA[3] = {
	"Demuestra el teorema formando un cuadrado grande de lado (a + b) con cuatro triángulos "
	"rectángulos que dejan un cuadrado central de área c².",
	"Demuestra el teorema construyendo un cuadrado de lado c con cuatro triángulos rectángulos "
	"y un pequeño cuadrado central de lado (b - a).",
	"Demuestra el teorema uniendo dos triángulos rectángulos para formar un trapecio, igualando "
	"su área total con la de los tres triángulos interiores."
};

// ==========================================================
//  PANEL IZQUIERDO: nombre de la demostracion + botones
// ==========================================================
// posicion de los botones (en coordenadas del panel)
const float BOT_Y = 30, BOT_W = 105, BOT_H = 36;
float botonX(int i) { return 25 + i * (BOT_W + 15); }

void dibujarPanel() {
	// fondo negro
	glColor3f(0, 0, 0);
	glBegin(GL_QUADS);
		glVertex2f(0, 0); glVertex2f(PANEL, 0); glVertex2f(PANEL, 625); glVertex2f(0, 625);
	glEnd();
	
	// nombre de la demostracion (Arial Black grande)
	const float BLANCO[3] = {1, 1, 1}, AMARILLO[3] = {1.0f, 0.76f, 0.05f}, CLARO[3] = {0.88f, 0.88f, 0.88f};
	textoIzq(30, 540, NOMBRES[demostracionActual], ARIAL_BLACK, 48, BLANCO, 1);
	
	// origen y fecha (amarillo, cursiva) + historia y explicacion (blanco)
	int d = demostracionActual;
	float y = parrafo(30, 495, 345, ORIGEN[d], ARIAL_NEGRITA_CURSIVA, 19, 24, AMARILLO);
	y = parrafo(30, y - 14, 345, HISTORIA[d], ARIAL, 17, 22, CLARO);
	parrafo(30, y - 12, 345, IDEA[d], ARIAL, 17, 22, CLARO);
	
	// botones: el activo en blanco, los demas en gris
	const float NEGRO[3] = {0.08f, 0.08f, 0.08f}, GRIS[3] = {0.70f, 0.70f, 0.70f};
	for (int i = 0; i < 3; i++) {
		float x0 = botonX(i);
		if (i == demostracionActual) glColor3f(0.93f, 0.93f, 0.93f);
		else if (i == botonHover)    glColor3f(0.50f, 0.50f, 0.50f);
		else                         glColor3f(0.35f, 0.35f, 0.35f);
		glBegin(GL_QUADS);
			glVertex2f(x0, BOT_Y); glVertex2f(x0 + BOT_W, BOT_Y);
			glVertex2f(x0 + BOT_W, BOT_Y + BOT_H); glVertex2f(x0, BOT_Y + BOT_H);
		glEnd();
		texto(x0 + BOT_W / 2, BOT_Y + BOT_H / 2, BOTONES[i], ARIAL_NEGRITA, 15,
		      i == demostracionActual ? NEGRO : GRIS, 1);
	}
}

// devuelve el boton que esta en la posicion del mouse (o -1)
int botonEn(int mx, int my) {
	float x = mx * (float)PANEL / panelPx();                  // pixeles -> coordenadas del panel
	float y = (altoVentana - my) * 625.0f / altoVentana;
	for (int i = 0; i < 3; i++)
		if (x >= botonX(i) && x <= botonX(i) + BOT_W && y >= BOT_Y && y <= BOT_Y + BOT_H) return i;
	return -1;
}

void dibujarCarrusel() {
	const float sep = 22, y = 22;
	float x0 = 312.5f - (pasos - 1) * sep / 2;
	for (int i = 0; i < pasos; i++) {
		if (i == pasoActual)     { glColor3f(1.0f, 0.76f, 0.05f);  circuloLleno(x0 + i * sep, y, 7); }  // paso actual
		else if (i < pasoActual) { glColor3f(0.75f, 0.75f, 0.75f); circuloLleno(x0 + i * sep, y, 5); }  // ya vistos
		else                     { glColor3f(0.35f, 0.35f, 0.35f); circuloLleno(x0 + i * sep, y, 5); }  // por ver
	}
}
