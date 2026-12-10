// ============================================================
// Juego.h
// Clase NUEVA (no existe en el material del docente).
// Coordina toda la partida: tiempo, aparicion de personas, ascensor,
// puntaje y descuentos finales. NO dibuja nada: la interfaz (Raylib)
// solo llamara a sus metodos publicos.
//
// estadoJuego:  0 = menu
//               1 = partida
//               2 = penalizaciones (se muestran los -5 uno por uno)
//               3 = resultados
// ============================================================
#ifndef JUEGO_H
#define JUEGO_H

#include "Configuracion.h"
#include "Persona.h"
#include "Edificio.h"
#include "Ascensor.h"

class Juego {
private:
    Edificio edificio;
    Ascensor ascensor;
    int puntaje;
    int entregadas;
    int pendientes;
    int penalizacionesAplicadas;
    float tiempo;              // segundos que FALTAN para terminar (30 -> 0)
    float tiempoGeneracion;    // marca del reloj en la que toca la proxima aparicion
                               // (25, 20, 15, 10, 5). En 0 o menos ya no aparecen mas.
    float tiempoDescuento;     // tiempo acumulado del aviso -5 actual
    int estadoJuego;

public:

    // NUEVO: Constructor -> todo limpio y en el menu
    Juego() {
        reiniciar();
    }

    // NUEVO: limpia todos los datos y vuelve al menu
    void reiniciar() {
        edificio.reiniciar();
        ascensor.reiniciar();
        puntaje = 0;
        entregadas = 0;
        pendientes = 0;
        penalizacionesAplicadas = 0;
        tiempo = DURACION;
        tiempoGeneracion = DURACION - INTERVALO;
        tiempoDescuento = 0;
        estadoJuego = 0;
    }

    // NUEVO: empieza una partida nueva.
    // En t = 0 aparecen las primeras personas y se procesa el piso 0.
    void iniciar() {
        reiniciar();
        estadoJuego = 1;
        generarPersonas();
        procesarPiso();
    }

    // NUEVO: controles. Solo funcionan durante la partida.
    void subirAscensor() {
        if (estadoJuego == 1) {
            ascensor.subir();
        }
    }

    void bajarAscensor() {
        if (estadoJuego == 1) {
            ascensor.bajar();
        }
    }

    // NUEVO: se llama una vez por frame con dt = segundos desde el frame anterior.
    // El dt se divide en TRAMOS que terminan en el proximo evento
    // (fin de partida, aparicion de personas o llegada del ascensor),
    // para que ningun evento se pierda ni ocurra fuera de orden.
    void actualizar(float dt) {
        if (estadoJuego == 2) {
            actualizarDescuentos(dt);
            return;
        }
        if (estadoJuego != 1) {
            return;
        }

        float restante = dt;

        while (restante > 0 && estadoJuego == 1) {

            // 1) El tramo es el menor entre: lo que queda del frame,
            //    el tiempo de partida, la proxima aparicion y la llegada.
            float tramo = restante;
            if (tiempo < tramo) {
                tramo = tiempo;
            }
            if (tiempoGeneracion > 0 && tiempo - tiempoGeneracion < tramo) {
                tramo = tiempo - tiempoGeneracion;
            }
            if (ascensor.estaEnMovimiento()) {
                float faltaLlegar = VELOCIDAD - ascensor.getTiempoMovimiento();
                if (faltaLlegar < tramo) {
                    tramo = faltaLlegar;
                }
            }

            // 2) Avanzamos el reloj ese tramo
            restante = restante - tramo;
            tiempo = tiempo - tramo;

            // 3) Si se acabo el tiempo, el fin de partida tiene prioridad:
            //    no hay llegada, entrega ni aparicion en t = 30.
            if (tiempo <= 0) {
                finalizar();
                return;
            }

            // 4) Movimiento y apariciones de este tramo
            bool llego = ascensor.actualizarMovimiento(tramo);
            bool aparecieron = false;
            if (tiempoGeneracion > 0 && tiempo <= tiempoGeneracion) {
                generarPersonas();
                tiempoGeneracion = tiempoGeneracion - INTERVALO;
                aparecieron = true;
            }

            // 5) Si llego a un piso o aparecio gente, se procesa el piso
            if (llego || aparecieron) {
                procesarPiso();
            }
        }
    }

    // NUEVO: primero entrega (suma puntos) y despues recoge.
    // Solo con el ascensor detenido y durante la partida.
    void procesarPiso() {
        if (estadoJuego != 1 || ascensor.estaEnMovimiento()) {
            return;
        }

        int cantidad = ascensor.entregarPersonas(edificio);
        entregadas = entregadas + cantidad;
        sumarPuntos(cantidad * PUNTOS_ENTREGA);

        ascensor.recogerPersonas(edificio);
    }

    // NUEVO: hace aparecer PERSONAS_POR_INTERVALO personas
    void generarPersonas() {
        edificio.generarPersonas(PERSONAS_POR_INTERVALO);
    }

    // NUEVO: suma puntos al puntaje
    void sumarPuntos(int cantidad) {
        puntaje = puntaje + cantidad;
    }

    // NUEVO: aplica UN descuento (codigo de la Guia). Nunca deja el puntaje negativo,
    // pero el descuento se cuenta igual para mostrar el aviso -5.
    void descontarPuntos() {
        penalizacionesAplicadas++;
        puntaje = puntaje - PUNTOS_DESCUENTO;
        if (puntaje < 0) {
            puntaje = 0;
        }
    }

    // NUEVO: termina la partida (solo una vez, desde el estado 1)
    void finalizar() {
        if (estadoJuego != 1) {
            return;
        }

        tiempo = 0;
        pendientes = edificio.contarPendientes(0);   // recursivo
        penalizacionesAplicadas = 0;
        tiempoDescuento = 0;
        estadoJuego = 2;

        if (pendientes == 0) {        // sin pendientes, directo a resultados
            estadoJuego = 3;
        }
    }

    // NUEVO: cada TIEMPO_DESCUENTO segundos aplica un -5.
    // Cuando ya se aplicaron todos, espera un intervalo mas (para ver el ultimo
    // aviso) y pasa a resultados.
    void actualizarDescuentos(float dt) {
        if (estadoJuego != 2) {
            return;
        }

        tiempoDescuento = tiempoDescuento + dt;

        while (tiempoDescuento >= TIEMPO_DESCUENTO && estadoJuego == 2) {
            tiempoDescuento = tiempoDescuento - TIEMPO_DESCUENTO;

            if (penalizacionesAplicadas < pendientes) {
                descontarPuntos();
            }
            else {
                estadoJuego = 3;
            }
        }
    }

    // ---------- Consultas para la interfaz y las pruebas (NUEVO) ----------

    int getPuntaje() {
        return puntaje;
    }

    int getEntregadas() {
        return entregadas;
    }

    int getPendientes() {
        return pendientes;
    }

    int getPenalizacionesAplicadas() {
        return penalizacionesAplicadas;
    }

    float getTiempo() {
        return tiempo;
    }

    int getEstadoJuego() {
        return estadoJuego;
    }

    // Puntos ganados por entregas (sin descuentos)
    int getPuntosGanados() {
        return entregadas * PUNTOS_ENTREGA;
    }

    // Penalizacion teorica: pendientes x 5 (puede ser mayor que lo que se desconto)
    int getPenalizacionTotal() {
        return pendientes * PUNTOS_DESCUENTO;
    }

    int getCantidadPersonas() {
        return edificio.getCantidadPersonas();
    }

    int getPisoAscensor() {
        return ascensor.getPisoActual();
    }

    int getPisoObjetivoAscensor() {
        return ascensor.getPisoObjetivo();
    }

    bool ascensorEnMovimiento() {
        return ascensor.estaEnMovimiento();
    }

    // Avance del traslado entre 0 y 1 (para dibujar la cabina entre pisos)
    float getProgresoMovimiento() {
        return ascensor.getTiempoMovimiento() / VELOCIDAD;
    }

    int getCantidadPasajeros() {
        return ascensor.getCantidadPasajeros();
    }

    // Destino del pasajero de esa posicion (-1 si no existe)
    int getDestinoPasajero(int posicion) {
        Persona* p = edificio.obtenerPersona(ascensor.obtenerPasajero(posicion));
        if (p != nullptr) {
            return p->getDestino();
        }
        return -1;
    }

    int getCantidadEsperando(int piso) {
        return edificio.contarEsperando(piso);
    }

    // Destino de la persona que espera en esa posicion del piso (-1 si no existe)
    int getDestinoEsperando(int piso, int posicion) {
        Persona* p = edificio.obtenerPersona(edificio.obtenerPersonaEsperando(piso, posicion));
        if (p != nullptr) {
            return p->getDestino();
        }
        return -1;
    }
};

#endif
