#include "opengl.h"
#include "globales.h"
#include "figuras.h"

// normal de una cara lateral, orientada hacia afuera del prisma
static void normalHaciaAfuera(
	double p1x, double p1y, double p1z,
	double p2x, double p2y, double p2z,
	double p3x, double p3y, double p3z,
	double cx, double cy, double cz
) {
	double ux = p2x - p1x, uy = p2y - p1y, uz = p2z - p1z;
	double vx = p3x - p1x, vy = p3y - p1y, vz = p3z - p1z;
	double nx = uy * vz - uz * vy;                       // producto cruz
	double ny = uz * vx - ux * vz;
	double nz = ux * vy - uy * vx;
	double len = sqrt(nx * nx + ny * ny + nz * nz);
	if (len > 1e-6) { nx /= len; ny /= len; nz /= len; }
	// si apunta hacia el centro del prisma, se invierte
	double mx = 0.5 * (p1x + p2x) - cx, my = 0.5 * (p1y + p2y) - cy, mz = 0.5 * (p1z + p2z) - cz;
	if (nx * mx + ny * my + nz * mz < 0.0) { nx = -nx; ny = -ny; nz = -nz; }
	glNormal3d(nx, ny, nz);
}

// Triangulo 3D: cara de adelante en z = 0 y profundidad de 100 px hacia atras, con luz
void dibujarTriangulo(float v1x, float v1y, float v2x, float v2y, float v3x, float v3y,
                      float r, float g, float b, float a) {
	if (a <= 0.01f) return;
	glEnable(GL_LIGHTING);
	GLfloat mat_ambient[]   = {r * 0.6f, g * 0.6f, b * 0.6f, a};
	GLfloat mat_diffuse[]   = {r, g, b, a};
	GLfloat mat_specular[]  = {0.25f, 0.25f, 0.25f, a};
	GLfloat mat_shininess[] = {30};
	glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT,   mat_ambient);
	glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,   mat_diffuse);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR,  mat_specular);
	glMaterialfv(GL_FRONT_AND_BACK, GL_SHININESS, mat_shininess);
	glEnable(GL_POLYGON_OFFSET_FILL);                    // las aristas se ven encima de las caras
	glPolygonOffset(1, 1);
	
	double zF = 0, zD = -PROF;                           // cara de adelante y cara de atras
	glBegin(GL_TRIANGLES);
		glNormal3f(0, 0, 1);                             // adelante
		glVertex3d(v1x, v1y, zF); glVertex3d(v2x, v2y, zF); glVertex3d(v3x, v3y, zF);
		glNormal3f(0, 0, -1);                            // atras
		glVertex3d(v1x, v1y, zD); glVertex3d(v3x, v3y, zD); glVertex3d(v2x, v2y, zD);
	glEnd();
	
	double cx = (v1x + v2x + v3x) / 3.0, cy = (v1y + v2y + v3y) / 3.0, cz = 0.5 * (zF + zD);
	double px[4] = {v1x, v2x, v3x, v1x}, py[4] = {v1y, v2y, v3y, v1y};
	glBegin(GL_QUADS);                                   // las 3 caras laterales
	for (int i = 0; i < 3; ++i) {
		normalHaciaAfuera(px[i], py[i], zF, px[i + 1], py[i + 1], zF, px[i + 1], py[i + 1], zD, cx, cy, cz);
		glVertex3d(px[i], py[i], zF);         glVertex3d(px[i + 1], py[i + 1], zF);
		glVertex3d(px[i + 1], py[i + 1], zD); glVertex3d(px[i], py[i], zD);
	}
	glEnd();
	glDisable(GL_POLYGON_OFFSET_FILL);
	glDisable(GL_LIGHTING);
	
	// aristas de tiza: adelante (fuertes), atras y laterales (suaves)
	glLineWidth(2.0);
	glColor4f(C_TIZA[0], C_TIZA[1], C_TIZA[2], 0.9f * a);
	glBegin(GL_LINE_LOOP); for (int i = 0; i < 3; i++) glVertex3d(px[i], py[i], zF); glEnd();
	glColor4f(C_TIZA[0], C_TIZA[1], C_TIZA[2], 0.35f * a);
	glBegin(GL_LINE_LOOP); for (int i = 0; i < 3; i++) glVertex3d(px[i], py[i], zD); glEnd();
	glBegin(GL_LINES);
	for (int i = 0; i < 3; i++) { glVertex3d(px[i], py[i], zF); glVertex3d(px[i], py[i], zD); }
	glEnd();
}

// triangulo con el angulo recto en el origen: cateto b en +x y cateto a en +y
void dibujarPose(Pose p, const float* col, float alfa) {
	glPushMatrix();
	glTranslatef(p.x, p.y, 0);
	glRotatef(p.ang, 0, 0, 1);
	dibujarTriangulo(0, 0, CB * K * p.k, 0, 0, CA * K * p.k, col[0], col[1], col[2], alfa);
	glPopMatrix();
}

// marca del angulo recto
void marcaRecta(Pose p, float alfa) {
	if (alfa <= 0.01f) return;
	float m = 14;
	glColor4f(0.14f, 0.15f, 0.20f, alfa);
	glBegin(GL_LINE_STRIP);
		glVertex2f(p.x + m, p.y); glVertex2f(p.x + m, p.y + m); glVertex2f(p.x, p.y + m);
	glEnd();
}

// contorno trazado poco a poco (fraccion f del perimetro)
void contornoParcial(const float* p, int n, float f) {
	float total = 0;
	for (int i = 0; i < n; i++) {
		int j = (i + 1) % n;
		total += hypotf(p[2 * j] - p[2 * i], p[2 * j + 1] - p[2 * i + 1]);
	}
	float resto = f * total;
	glBegin(GL_LINE_STRIP);
	glVertex2f(p[0], p[1]);
	for (int i = 0; i < n && resto > 0; i++) {
		int j = (i + 1) % n;
		float dx = p[2 * j] - p[2 * i], dy = p[2 * j + 1] - p[2 * i + 1];
		float L = hypotf(dx, dy);
		float u = resto >= L ? 1 : resto / L;
		glVertex2f(p[2 * i] + dx * u, p[2 * i + 1] + dy * u);
		resto -= L;
	}
	glEnd();
}

void cuadradoLinea(float x0, float y0, float x1, float y1) {
	glBegin(GL_LINE_LOOP);
		glVertex2f(x0, y0); glVertex2f(x1, y0); glVertex2f(x1, y1); glVertex2f(x0, y1);
	glEnd();
}

// marca de angulo recto en (x,y) con lados hacia dx y dy
void marcaEsquina(float x, float y, float dx, float dy, const float* col, float alfa) {
	if (alfa <= 0.01f) return;
	glColor4f(col[0], col[1], col[2], alfa);
	glBegin(GL_LINE_STRIP);
		glVertex2f(x + dx, y); glVertex2f(x + dx, y + dy); glVertex2f(x, y + dy);
	glEnd();
}

void circuloLleno(float cx, float cy, float r) {
	glBegin(GL_POLYGON);
	for (int k = 0; k < 24; k++) glVertex2f(cx + cos(k * 2 * PI / 24) * r, cy + sin(k * 2 * PI / 24) * r);
	glEnd();
}
