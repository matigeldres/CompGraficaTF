#ifndef TEXTO_H
#define TEXTO_H

// ==========================================================
//  TEXTO CON FREETYPE (fuentes Arial)
//  "^" pone el siguiente caracter como superindice: "c^2"
// ==========================================================
enum { ARIAL, ARIAL_NEGRITA, ARIAL_CURSIVA, ARIAL_NEGRITA_CURSIVA, ARIAL_BLACK, NESTILOS };

void  iniciarFreeType();                                                     // abre los .ttf
int   leerCaracter(const char* s, int* i);                                   // UTF-8 -> codigo
float anchoTexto(const char* s, int estilo, int px);                         // mide un texto
void  textoIzq(float x, float y, const char* s, int estilo, int px, const float* col, float alfa);
void  texto(float x, float y, const char* s, int estilo, int px, const float* col, float alfa);
void  formula(float cx, float base, const char* s, float alto, const float* col, float alfa);
float parrafo(float x, float y, float anchoMax, const char* s, int estilo, int px, float interlineado,
              const float* col);                                             // con salto de linea

#endif
