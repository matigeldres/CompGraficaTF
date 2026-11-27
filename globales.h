#ifndef GLOBALES_H
#define GLOBALES_H

// ==========================================================
//  GLOBALES: constantes y variables que usan todos los modulos
// ==========================================================
// Las constantes (const) pueden ir en el .h: cada archivo tiene su copia.
//cantidad de demostraciones y de pasos de cada una
const int NDEMOS = 3;
const int PASOS_DEMO[NDEMOS] = {6, 5, 9};

const int fps = 60;

// ventana = panel (izquierda) + demostracion de 625 x 625 (derecha)
const int PANEL = 400;                       // ancho del panel

// true  = los pasos avanzan solos;  false = solo con las flechas
const bool  AUTOMATICO   = true;
const float ESPERA_PASO  = 1.5f;   // segundos quieto al terminar cada paso
const float ESPERA_FINAL = 4.0f;   // segundos quieto al final antes de pasar a la otra demostracion

// ----------------------------------------------------------
//  LINEA DE TIEMPO: cada paso anima desde INICIO hasta FIN (segundos)
// ----------------------------------------------------------
const float INICIO[NDEMOS][9] = {{0, 3, 6,  9, 15, 21},                  // demostracion 1
                                 {0, 3, 8, 12, 18},                      // demostracion 2
                                 {0, 3, 7, 10, 13, 16, 20, 24, 28}};     // demostracion 3
const float FIN[NDEMOS][9]    = {{3, 6, 9, 15, 21, 25},
                                 {3, 8, 12, 18, 25},
                                 {3, 7, 10, 13, 16, 20, 24, 28, 33}};

// ----------------------------------------------------------
//  MEDIDAS (en pixeles de la ventana 625 x 625)
// ----------------------------------------------------------
const float PI = 3.14159265f;
const float CA = 2.0f, CB = 3.0f, LADO = CA + CB;   // catetos a < b y lado a + b
const float K  = 58;                                // pixeles por unidad
const float SQX = 290, SQY = 130;                   // esquina inferior izquierda del cuadrado
const float PROF = 100;                             // profundidad de los triangulos 3D

// ----------------------------------------------------------
//  COLORES (estilo pizarra)
// ----------------------------------------------------------
const float C_FONDO[3]   = {0.12f, 0.12f, 0.14f};   // color inicial del cuadrado grande
const float C_TIZA[3]    = {0.95f, 0.95f, 0.90f};
const float C_TIZA_AM[3] = {1.00f, 0.90f, 0.42f};
const float C_HUECO[3]   = {0.80f, 0.74f, 0.38f};
const float C_REF[3]     = {0.98f, 0.80f, 0.40f};
const float C_COPIA[4][3]= {
	{0.96f, 0.48f, 0.42f},   // coral
	{0.40f, 0.85f, 0.62f},   // menta
	{0.45f, 0.70f, 0.98f},   // celeste
	{0.76f, 0.58f, 0.96f}    // lila
};
const float C_AMARILLO[3] = {1.00f, 0.76f, 0.05f};
const float C_OSCURO[3]   = {0.10f, 0.10f, 0.15f};

// ----------------------------------------------------------
//  VARIABLES COMPARTIDAS (se crean en globales.cpp)
// ----------------------------------------------------------
extern int pasos;                 // pasos de la demostracion actual
extern int demostracionActual;
extern int pasoActual;
extern int frameActual;
extern int msInicioPaso;          // momento (en ms) en que empezo el paso actual
extern int anchoVentana, altoVentana;
extern int botonHover;            // boton bajo el mouse (-1 = ninguno)
extern float t;                   // tiempo actual de la demostracion (segundos)

#endif
