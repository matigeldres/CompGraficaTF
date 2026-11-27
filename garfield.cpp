#include "opengl.h"
#include "globales.h"
#include "animacion.h"
#include "figuras.h"
#include "texto.h"
#include "garfield.h"

// ==========================================================
//  DEMOSTRACION 3: del trapecio (Garfield)  con a = 2, b = 3
// ==========================================================
const float C_NARANJA[3] = {0.98f, 0.62f, 0.28f};
const float C_LILA[3]    = {0.72f, 0.58f, 0.98f};
const float C_CELESTE[3] = {0.35f, 0.80f, 0.90f};
const float C_ROJO[3]    = {1.00f, 0.40f, 0.40f};

// la figura: origen (esquina inferior izquierda) y escala; en el paso 6 sube y se achica
float trapX = 230, trapY = 170, trapS = 1;

// punto (ux,uy) en unidades -> pantalla
float px3(float ux) { return trapX + ux * K * trapS; }
float py3(float uy) { return trapY + uy * K * trapS; }


void demostracion3() {
	const float a = CA, b = CB, h = CA + CB;        // catetos y altura del trapecio (a + b)
	
	// la figura sube y se achica para dejar lugar a las ecuaciones (paso 6)
	float u6 = suave(tramo(16.2f, 17.2f));
	trapX = mezcla(230, 255, u6);
	trapY = mezcla(170, 340, u6);
	trapS = mezcla(1, 0.7f, u6);
	float off = 18;                                  // separacion de las etiquetas
	
	// --- PASO 1: triangulo de abajo (catetos a vertical y b horizontal) ---
	Pose abajo = {px3(0), py3(0), 0, trapS};
	if (t < 1.0f) {
		float p[6] = {px3(0), py3(0), px3(b), py3(0), px3(0), py3(a)};
		glColor3fv(C_TIZA);
		contornoParcial(p, 3, suave(tramo(0.0f, 1.0f)));
	} else {
		dibujarPose(abajo, C_NARANJA, suave(tramo(1.0f, 2.0f)));
	}
	float aE = suave(tramo(1.8f, 2.6f));
	texto(px3(0) - off, py3(a / 2), "a", ARIAL_NEGRITA_CURSIVA, 24, C_CELESTE, aE);
	texto(px3(b / 2), py3(0) - off - 4, "b", ARIAL_NEGRITA_CURSIVA, 24, C_CELESTE, aE);
	texto(px3(1.25f), py3(0.75f), "c", ARIAL_NEGRITA_CURSIVA, 24, C_OSCURO, aE);
	
	// --- PASO 2: una copia gira 90 grados y se acomoda arriba ---
	if (t > 3.0f) {
		float u = suave(tramo(3.6f, 5.4f));
		Pose copia;
		copia.x   = mezcla(px3(b + 1.4f), px3(0), u);
		copia.y   = mezcla(py3(1.6f), py3(h), u) + sin(PI * u) * 40 * trapS;
		copia.ang = mezcla(0, -90, u);
		copia.k   = mezcla(0.55f, 1, u) * trapS;
		dibujarPose(copia, C_NARANJA, suave(tramo(3.0f, 3.4f)));
		
		// flecha curva + "GIRA 90"
		float aF = suave(tramo(3.3f, 3.7f)) * (1 - suave(tramo(5.4f, 5.9f)));
		if (aF > 0.01f) {
			float x0 = px3(b + 2.0f), y0 = py3(2.9f), xc = px3(b + 1.8f), yc = py3(h + 0.9f);
			float x1 = px3(a + 0.25f), y1 = py3(h + 0.05f);
			glColor4f(1, 1, 1, aF);
			glBegin(GL_LINE_STRIP);
			for (int i = 0; i <= 20; i++) {          // curva de Bezier
				float s = i / 20.0f;
				glVertex2f((1 - s) * (1 - s) * x0 + 2 * (1 - s) * s * xc + s * s * x1,
				           (1 - s) * (1 - s) * y0 + 2 * (1 - s) * s * yc + s * s * y1);
			}
			glEnd();
			glBegin(GL_LINES);                       // punta de la flecha
				glVertex2f(x1, y1); glVertex2f(x1 + 14, y1 + 9);
				glVertex2f(x1, y1); glVertex2f(x1 + 15, y1 - 6);
			glEnd();
			texto(px3(b + 2.3f), py3(h - 0.3f), "GIRA 90°", ARIAL_NEGRITA, 18, C_ROJO, aF);
		}
		float aE2 = suave(tramo(5.4f, 6.0f));
		texto(px3(a / 2), py3(h) + off, "a", ARIAL_NEGRITA_CURSIVA, 24, C_CELESTE, aE2);
		texto(px3(0) - off, py3(a + b / 2), "b", ARIAL_NEGRITA_CURSIVA, 24, C_CELESTE, aE2);
		texto(px3(0.8f), py3(3.9f), "c", ARIAL_NEGRITA_CURSIVA, 24, C_OSCURO, aE2);
	}
	
	// --- PASO 3: triangulo morado (sus dos lados c forman un angulo recto) ---
	float aM = suave(tramo(7.2f, 8.2f));
	if (aM > 0.01f) {
		dibujarTriangulo(px3(0), py3(a), px3(b), py3(0), px3(a), py3(h),
		                 C_LILA[0], C_LILA[1], C_LILA[2], 0.85f * aM);
		texto(px3(1.7f), py3(2.3f), "c", ARIAL_NEGRITA_CURSIVA, 24, C_OSCURO, suave(tramo(8.0f, 8.6f)));
	}
	// cota lateral "a + b"
	float aCota = suave(tramo(8.6f, 9.4f));
	if (aCota > 0.01f) {
		float xc = px3(0) - 38 * trapS;
		glColor4f(C_CELESTE[0], C_CELESTE[1], C_CELESTE[2], aCota);
		glLineWidth(1.5);
		glBegin(GL_LINES);
			glVertex2f(xc, py3(0)); glVertex2f(xc, py3(h));
			glVertex2f(xc - 7, py3(0)); glVertex2f(xc + 7, py3(0));
			glVertex2f(xc - 7, py3(h)); glVertex2f(xc + 7, py3(h));
		glEnd();
		glLineWidth(2.0);
		texto(xc - 40, py3(h / 2), "a + b", ARIAL_NEGRITA_CURSIVA, 24, C_CELESTE, aCota);
	}
	
	// --- PASO 4: se resalta el trapecio (bases a y b, altura a + b) ---
	float aT = 1 - suave(tramo(16.0f, 16.5f));
	if (t > 10.2f && aT > 0.01f) {
		float q[8] = {px3(0), py3(0), px3(b), py3(0), px3(a), py3(h), px3(0), py3(h)};
		glColor4f(C_CELESTE[0], C_CELESTE[1], C_CELESTE[2], aT);
		glLineWidth(3.5);
		contornoParcial(q, 4, suave(tramo(10.2f, 11.2f)));
		glLineWidth(2.0);
	}
	float aR = suave(tramo(11.0f, 11.6f));
	marcaEsquina(px3(0), py3(0), 12, 12, C_CELESTE, aR);
	marcaEsquina(px3(0), py3(h), 12, -12, C_CELESTE, aR);
	
	// --- PASO 5: trapecio = triangulo + triangulo + triangulo morado ---
	float aI = suave(tramo(13.3f, 14.3f)) * (1 - suave(tramo(16.0f, 16.4f)));
	if (aI > 0.01f) {
		float y = 85;
		glColor4f(C_CELESTE[0], C_CELESTE[1], C_CELESTE[2], aI);   // trapecio
		glBegin(GL_QUADS);
			glVertex2f(150, y); glVertex2f(195, y); glVertex2f(188, y + 28); glVertex2f(157, y + 28);
		glEnd();
		texto(222, y + 14, "=", ARIAL_NEGRITA_CURSIVA, 24, C_TIZA, aI);
		dibujarTriangulo(250, y, 290, y, 290, y + 26, C_NARANJA[0], C_NARANJA[1], C_NARANJA[2], aI);
		texto(318, y + 14, "+", ARIAL_NEGRITA_CURSIVA, 24, C_TIZA, aI);
		dibujarTriangulo(345, y, 385, y, 385, y + 26, C_NARANJA[0], C_NARANJA[1], C_NARANJA[2], aI);
		texto(413, y + 14, "+", ARIAL_NEGRITA_CURSIVA, 24, C_TIZA, aI);
		dibujarTriangulo(440, y + 4, 485, y - 2, 470, y + 30, C_LILA[0], C_LILA[1], C_LILA[2], aI);
	}
	
	// --- PASOS 6 a 9: ecuaciones ---
	// cada linea: aparece en "desde", desaparece en "hasta", altura y color
	struct Linea { float desde, hasta, y, alto; const float* col; const char* s; };
	const Linea L[] = {
		// paso 6: area del trapecio de dos maneras
		{17.3f, 20.0f, 270, 24, C_TIZA,    "(a + b)·(a + b) / 2"},
		{18.4f, 20.0f, 228, 24, C_TIZA,    "= a·b/2 + a·b/2 + c·c/2"},
		// paso 7: simplificamos
		{20.3f, 24.0f, 270, 18, C_TIZA,    "(a + b)·(a + b) / 2 = ab/2 + ab/2 + c^2/2"},
		{21.6f, 24.0f, 225, 28, C_TIZA,    "(a + b)^2/2 = ab + c^2/2"},
		// paso 8: desarrollamos (a + b)^2
		{24.4f, 99.0f, 270, 18, C_TIZA,    "(a + b)^2 = a^2 + 2ab + b^2"},
		{25.6f, 99.0f, 225, 24, C_TIZA,    "a^2/2 + ab + b^2/2 = ab + c^2/2"},
		// paso 9: cancelamos ab y multiplicamos por 2
		{28.5f, 99.0f, 180, 28, C_AMARILLO, "a^2/2 + b^2/2 = c^2/2"},
	};
	for (int i = 0; i < 7; i++)
		formula(312, L[i].y, L[i].s, L[i].alto, L[i].col,
		        suave(tramo(L[i].desde, L[i].desde + 0.8f)) * (1 - suave(tramo(L[i].hasta, L[i].hasta + 0.4f))));
	
	float aB = suave(tramo(29.8f, 30.6f));
	if (aB > 0.01f) {
		glColor4f(C_LILA[0], C_LILA[1], C_LILA[2], aB);
		glLineWidth(3.0);
		glBegin(GL_LINE_LOOP);
			glVertex2f(150, 100); glVertex2f(475, 100); glVertex2f(475, 155); glVertex2f(150, 155);
		glEnd();
		glLineWidth(2.0);
		formula(312, 113, "a^2 + b^2 = c^2", 32, C_TIZA, aB);
	}
	texto(312, 72, "¡DEMOSTRADO!", ARIAL_NEGRITA, 18, C_ROJO, suave(tramo(31.0f, 31.6f)));
}
