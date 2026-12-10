// ============================================================
// Configuracion.h
// Constantes generales del juego Reto del Ascensor.
// Origen: NUEVO (valores acordados en la Guia Maestra, seccion 6.1).
// ============================================================
#ifndef CONFIGURACION_H
#define CONFIGURACION_H

const int PISOS = 5;                    // Pisos 0, 1, 2, 3, 4
const int DURACION = 60;                // Duracion de la partida en segundos
const int CAPACIDAD = 3;                // Personas que caben en el ascensor
const int INTERVALO = 5;                // Segundos entre apariciones
const int PERSONAS_POR_INTERVALO = 2;   // Personas nuevas en cada aparicion
const int PUNTOS_ENTREGA = 10;          // Puntos por persona entregada
const int PUNTOS_DESCUENTO = 5;         // Descuento por persona pendiente
const int MAX_PERSONAS = 100;           // Capacidad fisica (Vector y Matriz usan 100)
const float VELOCIDAD = 0.5;            // Segundos que tarda en pasar de un piso a otro
const float TIEMPO_DESCUENTO = 0.5;     // Segundos que se muestra cada aviso -5 al terminar
                                        // (propuesta de la etapa 4; la Guia no fijaba el valor)

// Restricciones para que todo funcione con estas estructuras:
// 2 <= PISOS <= 100, 1 <= CAPACIDAD <= 100, 1 <= MAX_PERSONAS <= 100,
// INTERVALO > 0, DURACION > 0, VELOCIDAD > 0, TIEMPO_DESCUENTO > 0.

#endif
