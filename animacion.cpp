#include "animacion.h"
#include "globales.h"

float min(float a, float b) {
	return a < b ? a : b;
}

float max(float a, float b) {
	return a > b ? a : b;
}

float clamp01(float x) { 
	return min(1, max(0, x)); 
}

float tramo(float t0, float t1) {
	return clamp01((t - t0) / (t1 - t0)); // 0..1 entre t0 y t1
}

float suave(float x) {
	x = clamp01(x); return x * x * (3 - 2 * x); 
}

float mezcla(float p, float q, float u) {
	return p + (q - p) * u; 
}
