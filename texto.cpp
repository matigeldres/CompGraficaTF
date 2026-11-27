#include "opengl.h"
#include <cstdio>
#include <cstring>
#include <ft2build.h>              // FreeType: textos con fuentes TrueType (Arial)
#include FT_FREETYPE_H
#include "texto.h"

// Cada letra se convierte en una textura y se dibuja como un rectangulo.
const char* ARCHIVO_FUENTE[NESTILOS] = {"arial.ttf", "arialbd.ttf", "ariali.ttf", "arialbi.ttf", "ariblk.ttf"};

FT_Library libreriaFT;
FT_Face    caraFT[NESTILOS];               // una "cara" por cada archivo .ttf
bool       caraOK[NESTILOS];

struct Glifo {                             // una letra ya convertida en textura
	GLuint tex;
	int w, h, izq, arriba, avance;         // tamano, posicion respecto a la linea base y avance
	float tu, tv;                          // parte usada de la textura (se rellena a potencia de 2)
	bool listo;
};
struct FuenteFT { int estilo, px; Glifo g[256]; };
FuenteFT* cacheFT[40];                     // fuentes ya creadas (estilo + tamano)
int nCacheFT = 0;

// lee un caracter con tilde/ñ (UTF-8) y devuelve su codigo (Latin-1 = Unicode 0..255)
int leerCaracter(const char* s, int* i) {
	unsigned char c = s[*i], n = s[*i + 1];
	if ((c == 0xC2 || c == 0xC3) && n >= 0x80 && n <= 0xBF) {
		*i += 2;
		return (c == 0xC3) ? n + 0x40 : n;
	}
	*i += 1;
	return c;
}

// abre los archivos .ttf (busca en "fuentes/", junto al programa y en C:/Windows/Fonts)
void iniciarFreeType() {
	if (FT_Init_FreeType(&libreriaFT)) { printf("No se pudo iniciar FreeType\n"); return; }
	const char* carpetas[3] = {"fuentes/", "", "C:/Windows/Fonts/"};
	for (int e = 0; e < NESTILOS; e++) {
		caraOK[e] = false;
		for (int c = 0; c < 3 && !caraOK[e]; c++) {
			char ruta[200];
			sprintf(ruta, "%s%s", carpetas[c], ARCHIVO_FUENTE[e]);
			caraOK[e] = (FT_New_Face(libreriaFT, ruta, 0, &caraFT[e]) == 0);
		}
		if (!caraOK[e]) printf("No se encontro la fuente %s\n", ARCHIVO_FUENTE[e]);
	}
}

FuenteFT* obtenerFuente(int estilo, int px) {
	for (int i = 0; i < nCacheFT; i++)
		if (cacheFT[i]->estilo == estilo && cacheFT[i]->px == px) return cacheFT[i];
	FuenteFT* f = new FuenteFT();              // "()" deja todo en cero
	f->estilo = estilo; f->px = px;
	if (nCacheFT < 40) cacheFT[nCacheFT++] = f;
	return f;
}

int potencia2(int n) { int p = 1; while (p < n) p *= 2; return p; }

// convierte una letra en textura la primera vez que se usa
Glifo& obtenerGlifo(FuenteFT* f, int c) {
	Glifo& g = f->g[c & 255];
	if (g.listo) return g;
	g.listo = true;
	if (!caraOK[f->estilo]) return g;
	FT_Face cara = caraFT[f->estilo];
	FT_Set_Pixel_Sizes(cara, 0, f->px);
	if (FT_Load_Char(cara, c, FT_LOAD_RENDER)) return g;
	FT_Bitmap& bm = cara->glyph->bitmap;
	g.w = bm.width; g.h = bm.rows;
	g.izq = cara->glyph->bitmap_left;
	g.arriba = cara->glyph->bitmap_top;
	g.avance = cara->glyph->advance.x >> 6;
	if (g.w == 0 || g.h == 0) return g;                   // espacio: solo avanza
	
	int tw = potencia2(g.w), th = potencia2(g.h);         // OpenGL 1.1: texturas de potencia de 2
	unsigned char* datos = new unsigned char[tw * th]();
	for (int y = 0; y < g.h; y++)
		for (int x = 0; x < g.w; x++)
			datos[y * tw + x] = bm.buffer[y * bm.pitch + x];
	glGenTextures(1, &g.tex);
	glBindTexture(GL_TEXTURE_2D, g.tex);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_ALPHA, tw, th, 0, GL_ALPHA, GL_UNSIGNED_BYTE, datos);
	delete[] datos;
	g.tu = (float)g.w / tw; g.tv = (float)g.h / th;
	return g;
}

// dibuja (o solo mide, si dibujar = false) una cadena con su linea base en y; devuelve el ancho
float cadenaFT(float x, float y, const char* s, int estilo, int px, bool dibujar) {
	float x0 = x;
	FuenteFT* normal = obtenerFuente(estilo, px);
	FuenteFT* chica  = obtenerFuente(estilo, (int)(px * 0.62f));
	int i = 0;
	while (s[i]) {
		bool sup = (s[i] == '^' && s[i + 1]);
		if (sup) i++;
		int c = leerCaracter(s, &i);
		Glifo& g = obtenerGlifo(sup ? chica : normal, c);
		float yb = sup ? y + px * 0.42f : y;              // el superindice va mas arriba
		if (dibujar && g.tex && g.w > 0) {
			float gx = x + g.izq, gy = yb + g.arriba;     // esquina superior izquierda de la letra
			glBindTexture(GL_TEXTURE_2D, g.tex);
			glBegin(GL_QUADS);
				glTexCoord2f(0, 0);       glVertex2f(gx, gy);
				glTexCoord2f(g.tu, 0);    glVertex2f(gx + g.w, gy);
				glTexCoord2f(g.tu, g.tv); glVertex2f(gx + g.w, gy - g.h);
				glTexCoord2f(0, g.tv);    glVertex2f(gx, gy - g.h);
			glEnd();
		}
		x += g.avance;
	}
	return x - x0;
}

float anchoTexto(const char* s, int estilo, int px) { return cadenaFT(0, 0, s, estilo, px, false); }

// texto alineado a la izquierda, con su linea base en (x, y)
void textoIzq(float x, float y, const char* s, int estilo, int px, const float* col, float alfa) {
	if (alfa <= 0.01f) return;
	GLboolean prof = glIsEnabled(GL_DEPTH_TEST);
	glDisable(GL_DEPTH_TEST);                         // el texto siempre se ve por encima
	glDisable(GL_LIGHTING);
	glEnable(GL_TEXTURE_2D);
	glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
	glColor4f(col[0], col[1], col[2], alfa);
	cadenaFT(x, y, s, estilo, px, true);
	glDisable(GL_TEXTURE_2D);
	if (prof) glEnable(GL_DEPTH_TEST);
}

// texto centrado en (x, y)
void texto(float x, float y, const char* s, int estilo, int px, const float* col, float alfa) {
	if (alfa <= 0.01f) return;
	textoIzq(x - anchoTexto(s, estilo, px) / 2, y - px * 0.36f, s, estilo, px, col, alfa);
}

// formula centrada en cx, con su linea base en "base"; "alto" = altura de las letras
void formula(float cx, float base, const char* s, float alto, const float* col, float alfa) {
	if (alfa <= 0.01f) return;
	int px = (int)(alto * 1.35f);
	int estilo = (alto >= 28) ? ARIAL_NEGRITA_CURSIVA : ARIAL_CURSIVA;
	textoIzq(cx - anchoTexto(s, estilo, px) / 2, base, s, estilo, px, col, alfa);
}

// escribe un parrafo cortando las lineas para que no pasen de "anchoMax"; devuelve donde termino
float parrafo(float x, float y, float anchoMax, const char* s, int estilo, int px, float interlineado,
              const float* col) {
	char linea[400] = "", prueba[600], palabra[100];
	int i = 0;
	while (s[i]) {
		while (s[i] == ' ') i++;                     // leer la siguiente palabra
		int j = 0;
		while (s[i] && s[i] != ' ' && j < 99) palabra[j++] = s[i++];
		palabra[j] = 0;
		if (j == 0) break;
		if (linea[0]) sprintf(prueba, "%s %s", linea, palabra);
		else          strcpy(prueba, palabra);
		if (linea[0] && anchoTexto(prueba, estilo, px) > anchoMax) {   // no entra: nueva linea
			textoIzq(x, y, linea, estilo, px, col, 1);
			y -= interlineado;
			strcpy(linea, palabra);
		} else strcpy(linea, prueba);
	}
	if (linea[0]) { textoIzq(x, y, linea, estilo, px, col, 1); y -= interlineado; }
	return y;
}
