#ifndef CONTROL_H
#define CONTROL_H

// ==========================================================
//  CONTROL: pasos, demostraciones, dibujo y eventos (teclado, mouse, tiempo)
// ==========================================================
void irPaso(int p);
void irDemostracion(int d);
void display_cb();
void special_cb(int key, int x, int y);
void mouse_cb(int boton, int estado, int x, int y);
void movimiento_cb(int x, int y);
void update(int value);

#endif
