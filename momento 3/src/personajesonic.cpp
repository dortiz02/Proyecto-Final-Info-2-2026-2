#include "personajesonic.h"
#include <cmath>

PersonajeSonic::PersonajeSonic(double xInicial, double yInicial)
    : EntidadFisica(xInicial, yInicial, 40.0, 48.0, 1.0),
      vidas(3), anillos(0), enSuelo(true), mirandoDerecha(true),
      gravedad(980.0), coefFriccionActual(0.45) {
}

PersonajeSonic::~PersonajeSonic() {
}

void PersonajeSonic::actualizarFisica(double dt) {
    // Fisica 1: Desaceleracion horizontal por friccion (a_x = -sgn(vx) * mu * g)
    if (enSuelo && std::abs(vx) > 1.0) {
        double desaceleracion = coefFriccionActual * gravedad * dt;
        if (vx > 0.0) {
            vx -= desaceleracion;
            if (vx < 0.0) vx = 0.0;
        } else {
            vx += desaceleracion;
            if (vx > 0.0) vx = 0.0;
        }
    }

    // Movimiento parabolico bajo gravedad cuando no esta en el suelo
    if (!enSuelo) {
        vy += gravedad * dt;
    }

    x += vx * dt;
    y += vy * dt + 0.5 * (enSuelo ? 0.0 : gravedad) * dt * dt;
}

void PersonajeSonic::acelerarHorizontal(int direccion, double dt) {
    double aceleracion = 920.0;
    double velMaxima = 280.0;

    // Si pisa lodo (coefFriccion alto), la velocidad maxima baja
    if (coefFriccionActual > 0.75) {
        velMaxima = 140.0;
    }

    vx += direccion * aceleracion * dt;
    if (vx > velMaxima) vx = velMaxima;
    if (vx < -velMaxima) vx = -velMaxima;

    if (direccion > 0) {
        mirandoDerecha = true;
    } else if (direccion < 0) {
        mirandoDerecha = false;
    }
}

void PersonajeSonic::saltar(double velocidadBase) {
    if (enSuelo) {
        vy = -velocidadBase;
        enSuelo = false;
    }
}

void PersonajeSonic::aterrizarEn(double alturaPlataforma) {
    y = alturaPlataforma - alto;
    vy = 0.0;
    enSuelo = true;
}

void PersonajeSonic::agregarAnillo() {
    anillos++;
}

void PersonajeSonic::recibirDano() {
    if (vidas > 0) {
        vidas--;
    }
}

int PersonajeSonic::getVidas() const { return vidas; }
int PersonajeSonic::getAnillos() const { return anillos; }
bool PersonajeSonic::estaEnSuelo() const { return enSuelo; }
bool PersonajeSonic::estaMirandoDerecha() const { return mirandoDerecha; }
double PersonajeSonic::getCoefFriccion() const { return coefFriccionActual; }

void PersonajeSonic::setEnSuelo(bool estado) { enSuelo = estado; }
void PersonajeSonic::setCoefFriccion(double mu) {
    if (mu >= 0.0) {
        coefFriccionActual = mu;
    }
}
