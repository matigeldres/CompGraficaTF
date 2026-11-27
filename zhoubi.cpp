#include "opengl.h"
#include "globales.h"
#include "animacion.h"
#include "figuras.h"
#include "texto.h"
#include "zhoubi.h"

// cuadrado grande (su color es el "hueco" amarillo)
void base(float u) {
	float x0 = SQX, y0 = SQY, x1 = SQX + K * LADO, y1 = SQY + K * LADO;
	glColor3f(mezcla(C_FONDO[0], C_HUECO[0], u),
	          mezcla(C_FONDO[1], C_HUECO[1], u),
	          mezcla(C_FONDO[2], C_HUECO[2], u));
	glBegin(GL_QUADS);                                   // al fondo, detras de los triangulos
		glVertex3f(x0, y0, -PROF); glVertex3f(x1, y0, -PROF); glVertex3f(x1, y1, -PROF); glVertex3f(x0, y1, -PROF);
	glEnd();
}

// ----------------------------------------------------------
//  POSICIONES
// ----------------------------------------------------------
const Pose GRANDE = {182, 255, 0, 1.5f};   // pasos 1 y 2
const Pose CHICO  = {55,  235, 0, 1.0f};   // desde el paso 3

Pose poseReferencia() {
	float u = suave(tramo(6.3f, 7.6f));
	Pose p = {mezcla(GRANDE.x, CHICO.x, u), mezcla(GRANDE.y, CHICO.y, u), 0, mezcla(GRANDE.k, CHICO.k, u)};
	return p;
}

// copias (en unidades del cuadrado): 0 abajo-izq, 1 abajo-der, 2 arriba-der, 3 arriba-izq
const float POS_INI[4][3] = {{0, 0, 0}, {LADO, 0, 90}, {LADO, LADO, 180}, {0, LADO, -90}};   // hueco c^2
const float POS_FIN[4][3] = {{0, CB, 0}, {LADO, 0, 90}, {CB, LADO, 180}, {CB, CB, -90}};     // huecos a^2 y b^2
const float T_VUELO[4] = {9.2f, 10.4f, 11.6f, 12.8f};
const float DUR_VUELO  = 1.1f;

Pose poseCopia(int i) {
	float u = 0;
	if (i == 3)                u = suave(tramo(15.5f, 17.3f));   // primero este (en diagonal)
	else if (i == 0 || i == 2) u = suave(tramo(17.8f, 19.6f));   // luego estos dos
	Pose p;
	p.x   = SQX + K * mezcla(POS_INI[i][0], POS_FIN[i][0], u);
	p.y   = SQY + K * mezcla(POS_INI[i][1], POS_FIN[i][1], u);
	p.ang = POS_INI[i][2];
	p.k   = 1;
	return p;
}

void etiquetaLado(float ux, float uy, float dx, float dy, const char* s, float alfa) {
	texto(SQX + K * ux + dx, SQY + K * uy + dy, s, ARIAL, 14, C_TIZA, alfa);
}

// ==========================================================
//  DEMOSTRACION 1: por reordenamiento
// ==========================================================
void demostracion1() {

	//dibujar demostracion

	// --- PASO 3: cuadrado de lado a + b (se dibuja primero porque queda al fondo) ---
	float uB = suave(tramo(8.0f, 8.8f));
	if (t > 7.4f) {
		if (uB > 0.01f) base(uB);
		float q[8] = {SQX, SQY + K * LADO, SQX + K * LADO, SQY + K * LADO, SQX + K * LADO, SQY, SQX, SQY};
		glColor3fv(C_TIZA);
		contornoParcial(q, 4, suave(tramo(7.4f, 8.6f)));
	}

	// --- PASO 1: triangulo rectangulo ---
	Pose ref = poseReferencia();
	if (t < 1.0f) {
		float p[6] = {ref.x, ref.y, ref.x + CB * K * ref.k, ref.y, ref.x, ref.y + CA * K * ref.k};
		glColor3fv(C_TIZA);
		contornoParcial(p, 3, suave(tramo(0.0f, 1.0f)));
	} else {
		dibujarPose(ref, C_REF, suave(tramo(1.0f, 2.0f)));
	}
	float aEt = suave(tramo(1.8f, 2.6f));
	marcaRecta(ref, aEt);
	{
		float k = ref.k, c = sqrt(CA * CA + CB * CB);
		texto(ref.x - 18, ref.y + CA * K * k / 2, "a", ARIAL_NEGRITA_CURSIVA, 24, C_TIZA, aEt);
		texto(ref.x + CB * K * k / 2, ref.y - 24, "b", ARIAL_NEGRITA_CURSIVA, 24, C_TIZA, aEt);
		texto(ref.x + CB * K * k / 2 + 24 * CA / c, ref.y + CA * K * k / 2 + 24 * CB / c,
		      "c", ARIAL_NEGRITA_CURSIVA, 24, C_TIZA_AM, aEt);
	}

	// --- PASO 2: formula ---
	formula(312, 165, "a^2 + b^2 = c^2", 34, C_TIZA,
	        suave(tramo(3.2f, 4.2f)) * (1 - suave(tramo(6.0f, 6.6f))));

	// --- PASOS 4 y 5: las 4 copias ---
	for (int i = 0; i < 4; i++) {
		float t0 = T_VUELO[i];
		if (t < t0) continue;
		Pose destino = poseCopia(i);
		if (t < t0 + DUR_VUELO) {                    // vuelo en arco desde el triangulo chico
			float u = suave((t - t0) / DUR_VUELO);
			Pose p;
			p.x   = mezcla(ref.x, destino.x, u);
			p.y   = mezcla(ref.y, destino.y, u) + sin(PI * u) * 60;
			p.ang = mezcla(0, destino.ang, u);
			p.k   = 1;
			dibujarPose(p, C_COPIA[i]);
		} else {
			dibujarPose(destino, C_COPIA[i]);
		}
	}

	// --- resaltados en el hueco ---
	glLineWidth(3.0);
	float aC = suave(tramo(14.0f, 14.8f)) * (1 - suave(tramo(15.0f, 15.5f)));
	if (aC > 0.01f) {
		glColor4f(C_TIZA_AM[0], C_TIZA_AM[1], C_TIZA_AM[2], aC);
		glBegin(GL_LINE_LOOP);
			glVertex2f(SQX + K * CB,   SQY);
			glVertex2f(SQX + K * LADO, SQY + K * CB);
			glVertex2f(SQX + K * CA,   SQY + K * LADO);
			glVertex2f(SQX,            SQY + K * CA);
		glEnd();
	}
	float aQ = suave(tramo(21.0f, 21.8f));
	if (aQ > 0.01f) {
		glColor4f(C_TIZA_AM[0], C_TIZA_AM[1], C_TIZA_AM[2], aQ);
		cuadradoLinea(SQX, SQY, SQX + K * CB, SQY + K * CB);                         // b^2
		cuadradoLinea(SQX + K * CB, SQY + K * CB, SQX + K * LADO, SQY + K * LADO);   // a^2
	}
	glLineWidth(2.0);

	// --- etiquetas del cuadrado ---
	texto(SQX + K * LADO / 2, SQY + K * LADO / 2, "c^2", ARIAL_NEGRITA_CURSIVA, 24, C_TIZA_AM, aC);
	const float d = 16;
	etiquetaLado(CB / 2,      0,     0, -d, "b", aC);
	etiquetaLado(CB + CA / 2, 0,     0, -d, "a", aC);
	etiquetaLado(LADO, CB / 2,       d, 0, "b", aC);
	etiquetaLado(LADO, CB + CA / 2,  d, 0, "a", aC);
	etiquetaLado(CA / 2,      LADO,  0, d, "a", aC);
	etiquetaLado(CA + CB / 2, LADO,  0, d, "b", aC);
	etiquetaLado(0, CA / 2,         -d, 0, "a", aC);
	etiquetaLado(0, CA + CB / 2,    -d, 0, "b", aC);

	float aM = suave(tramo(19.8f, 20.6f));
	etiquetaLado(CB / 2,      0,  0, -d, "b", aM);
	etiquetaLado(CB + CA / 2, 0,  0, -d, "a", aM);
	etiquetaLado(0, CB / 2,      -d, 0, "b", aM);
	etiquetaLado(0, CB + CA / 2, -d, 0, "a", aM);

	// --- PASO 6: a^2 y b^2 ---
	float aL = suave(tramo(21.6f, 22.4f));
	texto(SQX + K * CB / 2,        SQY + K * CB / 2,        "b^2", ARIAL_NEGRITA_CURSIVA, 24, C_TIZA_AM, aL);
	texto(SQX + K * (CB + CA / 2), SQY + K * (CB + CA / 2), "a^2", ARIAL_NEGRITA_CURSIVA, 24, C_TIZA_AM, aL);
	formula(312, 500, "a^2 + b^2 = c^2", 30, C_TIZA_AM, suave(tramo(22.6f, 23.6f)));
}
