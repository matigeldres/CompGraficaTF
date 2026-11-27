#ifndef ANIMACION_H
#define ANIMACION_H

// ==========================================================
//  ANIMACION: funciones para mover cosas en el tiempo
// ==========================================================
float min(float a, float b);
float max(float a, float b);
float clamp01(float x);                     // limita entre 0 y 1
float tramo(float t0, float t1);            // avance de 0 a 1 entre los segundos t0 y t1
float suave(float x);                       // arranca y frena despacio
float mezcla(float p, float q, float u);    // valor intermedio entre p y q

#endif
