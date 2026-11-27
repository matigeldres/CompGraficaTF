#ifndef FIGURAS_H
#define FIGURAS_H

// ==========================================================
//  FIGURAS: triangulos 3D (prismas) y figuras de apoyo
// ==========================================================
struct Pose { float x, y, ang, k; };    // angulo recto en (x,y), giro y escala

// triangulo 3D con 100 px de profundidad, iluminado
void dibujarTriangulo(float v1x, float v1y, float v2x, float v2y, float v3x, float v3y,
                      float r, float g, float b, float a);
// triangulo con el angulo recto en (p.x, p.y): cateto b en +x y cateto a en +y
void dibujarPose(Pose p, const float* col, float alfa = 1);
void marcaRecta(Pose p, float alfa);                                         // cuadradito de 90 grados
void marcaEsquina(float x, float y, float dx, float dy, const float* col, float alfa);
void contornoParcial(const float* p, int n, float f);                        // borde que se va dibujando
void cuadradoLinea(float x0, float y0, float x1, float y1);
void circuloLleno(float cx, float cy, float r);

#endif
