#include "opengl.h"
#include "globales.h"
#include "animacion.h"
#include "figuras.h"
#include "texto.h"
#include "bhaskara.h"

// ==========================================================
//  DEMOSTRACION 2: de Bhaskara (cuadrado de lado c)
// ==========================================================
const float A2 = 3, B2 = 4, C2 = 5; // catetos y hipotenusa (3-4-5)
const float K2 = 60; // pixeles por unidad
const float C_AZUL[3]    = {0.20f, 0.52f, 0.93f};
const float C_MORADO[3]  = {0.62f, 0.45f, 0.95f};

// centros de las 4 celdas del paso 2 (0, 90, 180 y 270 grados)
const float CELDA[4][2] = {{200, 440}, {430, 440}, {200, 215}, {430, 215}};
const float T_COPIA[4]  = {0, 4.0f, 4.7f, 5.4f};

// gira el punto (x,y) n veces 90 grados alrededor de (cx,cy)
void girar90(float x, float y, float cx, float cy, int n, float* rx, float* ry) {
	float dx = x - cx, dy = y - cy;
	for (int i = 0; i < n; i++) { float tmp = dx; dx = -dy; dy = tmp; }
	*rx = cx + dx; *ry = cy + dy;
}

// triangulo dibujado alrededor de su centro (centroide)
void trianguloCentro(float cx, float cy, float ang, float k, const float* col, float alfa) {
	glPushMatrix();
	glTranslatef(cx, cy, 0);
	glRotatef(ang, 0, 0, 1);
	glTranslatef(-B2 * K2 * k / 3, -A2 * K2 * k / 3, 0);
	dibujarTriangulo(0, 0, B2 * K2 * k, 0, 0, A2 * K2 * k, col[0], col[1], col[2], alfa);
	glPopMatrix();
}

// cuadrado grande: centro y escala (en el paso 4 sube y se achica para dejar lugar a las formulas)
float cuadX = 312, cuadY = 330, cuadS = 1;

// punto (ux,uy) del cuadrado (en unidades, de 0 a c) -> pantalla
void enCuadrado(float ux, float uy, float* x, float* y) {
	*x = cuadX + (ux - C2 / 2) * K2 * cuadS;
	*y = cuadY + (uy - C2 / 2) * K2 * cuadS;
}

// esquina del angulo recto del triangulo i dentro del cuadrado (vertices del hueco)
void esquinaHueco(int i, float* x, float* y) {
	float ux, uy;
	girar90(B2 * B2 / C2, A2 * B2 / C2, C2 / 2, C2 / 2, i, &ux, &uy);
	enCuadrado(ux, uy, x, y);
}

// posicion, angulo y escala del triangulo i segun el tiempo
void poseBhaskara(int i, float* x, float* y, float* ang, float* k) {
	// paso 1 -> paso 2: del centro a su celda
	float gx, gy, gang, gk = 0.75f;
	if (i == 0) {
		float u = suave(tramo(3.0f, 4.0f));
		gx = mezcla(312, CELDA[0][0], u); gy = mezcla(330, CELDA[0][1], u);
		gang = 0; gk = mezcla(1, 0.75f, u);
	} else {
		float u = suave(tramo(T_COPIA[i], T_COPIA[i] + 0.9f));
		gx = mezcla(CELDA[0][0], CELDA[i][0], u); gy = mezcla(CELDA[0][1], CELDA[i][1], u);
		gang = mezcla(0, 90 * i, u);
	}
	// paso 3: de la celda a su lugar dentro del cuadrado de lado c
	float ux, uy, sx, sy;
	girar90((C2 + B2 * B2 / C2) / 3, (A2 * B2 / C2) / 3, C2 / 2, C2 / 2, i, &ux, &uy);   // centroide
	enCuadrado(ux, uy, &sx, &sy);
	float angBase = atan2(-A2, -B2) * 180 / PI;          // giro para que la hipotenusa quede en el borde
	float u = suave(tramo(8.3f, 10.3f));
	*x = mezcla(gx, sx, u);
	*y = mezcla(gy, sy, u);
	*ang = mezcla(gang, 90 * i + angBase, u);
	*k = mezcla(gk, cuadS, u);
}

void demostracion2() {
	// el cuadrado sube y se achica en el paso 4
	float u4 = suave(tramo(12.0f, 13.0f));
	cuadY = mezcla(330, 440, u4);
	cuadS = mezcla(1, 0.62f, u4);
	
	// --- PASO 1: triangulo rectangulo (se traza y se rellena) ---
	float x, y, ang, k;
	poseBhaskara(0, &x, &y, &ang, &k);
	float rx = x - B2 * K2 * k / 3, ry = y - A2 * K2 * k / 3;     // angulo recto
	if (t < 1.0f) {
		float p[6] = {rx, ry, rx + B2 * K2 * k, ry, rx, ry + A2 * K2 * k};
		glColor3fv(C_TIZA);
		contornoParcial(p, 3, suave(tramo(0.0f, 1.0f)));
	}
	
	// --- PASOS 2 y 3: los 4 triangulos ---
	for (int i = 0; i < 4; i++) {
		if (i > 0 && t < T_COPIA[i]) continue;
		poseBhaskara(i, &x, &y, &ang, &k);
		trianguloCentro(x, y, ang, k, C_AZUL, i == 0 ? suave(tramo(1.0f, 2.0f)) : 1);
	}
	
	// etiquetas a, b, c y angulo recto del triangulo original (pasos 1 y 2)
	poseBhaskara(0, &x, &y, &ang, &k);
	rx = x - B2 * K2 * k / 3; ry = y - A2 * K2 * k / 3;
	float aE = suave(tramo(1.8f, 2.6f)) * (1 - suave(tramo(8.0f, 8.4f)));
	Pose recto = {rx, ry, 0, k};
	marcaRecta(recto, aE);
	texto(rx - 18, ry + A2 * K2 * k / 2, "a", ARIAL_NEGRITA_CURSIVA, 24, C_TIZA, aE);
	texto(rx + B2 * K2 * k / 2, ry - 22, "b", ARIAL_NEGRITA_CURSIVA, 24, C_TIZA, aE);
	texto(rx + B2 * K2 * k / 2 + 14, ry + A2 * K2 * k / 2 + 18, "c", ARIAL_NEGRITA_CURSIVA, 24, C_AMARILLO, aE);
	
	// grados de cada copia (paso 2)
	const char* GRADOS[4] = {"0°", "90°", "180°", "270°"};
	for (int i = 0; i < 4; i++) {
		float aG = (i == 0 ? suave(tramo(3.8f, 4.4f)) : suave(tramo(T_COPIA[i] + 0.6f, T_COPIA[i] + 1.1f)))
		           * (1 - suave(tramo(8.0f, 8.4f)));
		const float IZQ[4] = {-60, -90, -120, -45}, ARRIBA[4] = {90, 120, 45, 60};   // borde de cada copia girada
		texto(CELDA[i][0] + IZQ[i] + 20, CELDA[i][1] + ARRIBA[i] + 18, GRADOS[i], ARIAL_NEGRITA, 18, C_AMARILLO, aG);
	}
	
	// --- PASO 3: hueco central de lado (b - a) y borde del cuadrado de lado c ---
	float aH = suave(tramo(10.5f, 11.2f));
	if (aH > 0.01f) {
		glColor4f(C_AMARILLO[0], C_AMARILLO[1], C_AMARILLO[2], aH);
		glBegin(GL_QUADS);
		for (int i = 0; i < 4; i++) { esquinaHueco(i, &x, &y); glVertex3f(x, y, -PROF); }
		glEnd();
		texto(cuadX, cuadY, "b - a", ARIAL, 14, C_OSCURO, aH);
	}
	if (t > 10.0f) {
		float q[8];
		enCuadrado(0, C2, &q[0], &q[1]); enCuadrado(C2, C2, &q[2], &q[3]);
		enCuadrado(C2, 0, &q[4], &q[5]); enCuadrado(0, 0, &q[6], &q[7]);
		glColor3fv(C_MORADO);
		glLineWidth(3.0);
		contornoParcial(q, 4, suave(tramo(10.0f, 11.0f)));
		glLineWidth(2.0);
	}
	float aC = suave(tramo(11.0f, 11.8f));
	enCuadrado(C2 / 2, C2 + 0.45f, &x, &y);
	texto(x, y, "c", ARIAL_NEGRITA_CURSIVA, 24, C_AMARILLO, aC);
	// catetos marcados sobre el triangulo de arriba
	float hx, hy;
	girar90(B2 * B2 / C2, A2 * B2 / C2, C2 / 2, C2 / 2, 2, &hx, &hy);   // su angulo recto
	enCuadrado((hx + 0) / 2, (hy + C2) / 2 + 0.35f, &x, &y);
	texto(x, y, "a", ARIAL_NEGRITA_CURSIVA, 24, C_TIZA, aC);
	enCuadrado((hx + C2) / 2, (hy + C2) / 2 + 0.35f, &x, &y);
	texto(x, y, "b", ARIAL_NEGRITA_CURSIVA, 24, C_TIZA, aC);
	
	// --- PASO 4: el area del cuadrado de dos formas ---
	float f1 = suave(tramo(13.0f, 13.8f)), f2 = suave(tramo(14.5f, 15.3f)), f3 = suave(tramo(16.2f, 17.0f));
	float fuera = 1 - suave(tramo(18.0f, 18.5f));
	float brillo1 = f1 * (1 - suave(tramo(14.2f, 14.6f)));          // resalta el cuadrado grande
	float brillo2 = f2 * (1 - suave(tramo(15.9f, 16.3f)));          // resalta triangulos + hueco
	glLineWidth(4.0);
	if (brillo1 > 0.01f) {
		glColor4f(C_AMARILLO[0], C_AMARILLO[1], C_AMARILLO[2], brillo1);
		glBegin(GL_LINE_LOOP);
		enCuadrado(0, 0, &x, &y);   glVertex2f(x, y);
		enCuadrado(C2, 0, &x, &y);  glVertex2f(x, y);
		enCuadrado(C2, C2, &x, &y); glVertex2f(x, y);
		enCuadrado(0, C2, &x, &y);  glVertex2f(x, y);
		glEnd();
	}
	if (brillo2 > 0.01f) {
		glColor4f(1, 1, 1, brillo2);
		glBegin(GL_LINE_LOOP);
		for (int i = 0; i < 4; i++) { esquinaHueco(i, &x, &y); glVertex2f(x, y); }
		glEnd();
	}
	glLineWidth(2.0);
	formula(312, 285, "Área = c^2", 26, C_AMARILLO, f1 * fuera);
	formula(312, 235, "Área = 4·(ab/2) + (b - a)^2", 26, C_TIZA, f2 * fuera);
	formula(312, 185, "c^2 = 2ab + (b - a)^2", 26, C_AMARILLO, f3 * fuera);
	
	// --- PASO 5: simplificamos ---
	texto(312, 305, "(b - a)^2 = b^2 - 2ab + a^2", ARIAL_NEGRITA_CURSIVA, 24, C_TIZA,
	      0.85f * suave(tramo(18.5f, 19.2f)));
	formula(312, 250, "c^2 = 2ab + b^2 - 2ab + a^2", 26, C_TIZA, suave(tramo(19.2f, 20.0f)));
	formula(312, 195, "c^2 = a^2 + b^2", 30, C_TIZA, suave(tramo(20.6f, 21.4f)));
	float aR = suave(tramo(22.0f, 22.8f));
	if (aR > 0.01f) {
		glColor4f(C_AMARILLO[0], C_AMARILLO[1], C_AMARILLO[2], aR);
		glBegin(GL_QUADS);
			glVertex3f(130, 105, -2); glVertex3f(495, 105, -2); glVertex3f(495, 165, -2); glVertex3f(130, 165, -2);
		glEnd();
		formula(312, 120, "a^2 + b^2 = c^2", 34, C_OSCURO, aR);
	}
	texto(312, 65, "a = 3, b = 4:   3^2 + 4^2 = 9 + 16 = 25 = 5^2", ARIAL_NEGRITA_CURSIVA, 24,
	      C_AMARILLO, suave(tramo(23.4f, 24.2f)));
}
