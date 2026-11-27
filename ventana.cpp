#include "opengl.h"
#include "globales.h"
#include "ventana.h"

void luz() {
	glEnable(GL_BLEND);                                  // transparencias (desvanecidos)
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glEnable(GL_LINE_SMOOTH);
	
	glEnable(GL_LIGHT0);                                 // luz direccional blanca
	GLfloat ambiente[] = {0.30f, 0.30f, 0.30f, 1};       // luz ambiental para que los lados no queden negros
	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambiente);
	glEnable(GL_NORMALIZE);
	glDepthFunc(GL_LEQUAL);
	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

void reshape_cb (int w, int h) {
	if (w==0||h==0) return;
	anchoVentana = w;                // display_cb arma las dos zonas con este tamano
	altoVentana = h;
}

// prepara una zona de la ventana: viewport en pixeles y coordenadas de 0..ancho x 0..625
void zona(int x, int w, float ancho) {
	glViewport(x, 0, w, altoVentana);
	glMatrixMode (GL_PROJECTION);
	glLoadIdentity ();
	glOrtho(0, ancho, 0, 625, -1000, 1000);
	glMatrixMode (GL_MODELVIEW);
	glLoadIdentity();
}

// ancho en pixeles del panel (cambia si se agranda la ventana)
int panelPx() { return anchoVentana * PANEL / (PANEL + 625); }

// zona de la demostracion en 3D: perspectiva + camara que se mece con un seno
void zona3D(int x, int w, int ms) {
	glViewport(x, 0, w, altoVentana);
	glMatrixMode (GL_PROJECTION);
	glLoadIdentity ();
	gluPerspective(40, (double)w / altoVentana, 10, 5000);
	glMatrixMode (GL_MODELVIEW);
	glLoadIdentity();
	
	// a 858 px de distancia, con 40 grados, se ven justo los 625 px del grafico
	const float cx = 312.5f, cy = 312.5f, dist = 858;
	float s = ms / 1000.0f;
	float ojoX = cx + sin(s * 0.7f) * 120;               // de lado a lado
	float ojoY = cy + sin(s * 0.9f) * 90;                // de arriba a abajo
	gluLookAt(ojoX, ojoY, dist,  cx, cy, 0,  0, 1, 0);   // siempre mira al centro del grafico
	
	GLfloat light_pos[] = {0, 1, 1, 0};                  // luz direccional: del frente y un poco de arriba
	glLightfv(GL_LIGHT0, GL_POSITION, light_pos);
	glEnable(GL_DEPTH_TEST);
}
