#ifndef VENTANA_H
#define VENTANA_H

// ==========================================================
//  VENTANA: luz, tamano y zonas (panel 2D y demostracion 3D)
// ==========================================================
void luz();
void reshape_cb(int w, int h);
void zona(int x, int w, float ancho);       // zona 2D con glOrtho
int  panelPx();                             // ancho del panel en pixeles
void zona3D(int x, int w, int ms);          // zona 3D: perspectiva + camara que se mece + luz

#endif
