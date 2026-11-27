#include "opengl.h"
#include "globales.h"
#include "animacion.h"
#include "ventana.h"
#include "panel.h"
#include "zhoubi.h"
#include "bhaskara.h"
#include "garfield.h"
#include "control.h"

void irPaso(int p) {
	pasoActual = p;
	frameActual = 0;
	msInicioPaso = glutGet(GLUT_ELAPSED_TIME);
}

void irDemostracion(int d) {
	demostracionActual = d;
	pasos = PASOS_DEMO[d];
	irPaso(0);
}

void display_cb() {
	// los frames se calculan con el reloj real -> la animacion siempre avanza
	int ahora = glutGet(GLUT_ELAPSED_TIME);
	frameActual = (ahora - msInicioPaso) * fps / 1000;
	int d = demostracionActual;
	
	// avance automatico de pasos (y de demostracion al terminar)
	if (AUTOMATICO) {
		float transcurrido = frameActual / (float)fps;
		float duracion = FIN[d][pasoActual] - INICIO[d][pasoActual];
		if (pasoActual < pasos - 1 && transcurrido > duracion + ESPERA_PASO) irPaso(pasoActual + 1);
		else if (pasoActual == pasos - 1 && transcurrido > duracion + ESPERA_FINAL) irDemostracion((d + 1) % NDEMOS);
	}
	d = demostracionActual;
	
	// tiempo del paso actual
	t = min(INICIO[d][pasoActual] + frameActual / (float)fps, FIN[d][pasoActual]);
	
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glLineWidth(2.0);
	
	// zona izquierda: panel con nombre y botones (2D)
	glDisable(GL_DEPTH_TEST);
	zona(0, panelPx(), PANEL);
	dibujarPanel();
	
	// zona derecha: la demostracion en 3D (625 x 625), con la camara que se mece
	zona3D(panelPx(), anchoVentana - panelPx(), ahora);
	switch (demostracionActual) {
	case 0: demostracion1(); break;
	case 1: demostracion2(); break;
	case 2: demostracion3(); break;
	}
	glDisable(GL_DEPTH_TEST);
	
	// carrusel de pasos (2D, fijo debajo de la demostracion)
	zona(panelPx(), anchoVentana - panelPx(), 625);
	dibujarCarrusel();
	
	glutSwapBuffers();
	glutPostRedisplay();
}

void special_cb(int key, int x, int y) {
	switch(key) {
	case GLUT_KEY_LEFT:
		if (pasoActual > 0) irPaso(pasoActual - 1);
		break;
	case GLUT_KEY_RIGHT:
		if (pasoActual < pasos - 1) irPaso(pasoActual + 1);
		break;
	case GLUT_KEY_UP:
		irDemostracion((demostracionActual + 1) % NDEMOS);
		break;
	case GLUT_KEY_DOWN:
		irDemostracion((demostracionActual + NDEMOS - 1) % NDEMOS);
		break;
	}
}

void mouse_cb(int boton, int estado, int x, int y) {
	if (boton == GLUT_LEFT_BUTTON && estado == GLUT_DOWN) {
		int b = botonEn(x, y);
		if (b >= 0) irDemostracion(b);
	}
}

void movimiento_cb(int x, int y) {
	botonHover = botonEn(x, y);
	glutSetCursor(botonHover >= 0 ? GLUT_CURSOR_INFO : GLUT_CURSOR_LEFT_ARROW);
}

void update(int value) {
	glutPostRedisplay();        // redibuja ~60 veces por segundo
	glutTimerFunc(1000 / fps, update, 0);
}
