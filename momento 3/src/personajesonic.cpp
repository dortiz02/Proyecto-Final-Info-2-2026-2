#include "personajesonic.h"
#include <cmath>

PersonajeSonic::PersonajeSonic(double xInicial, double yInicial)
    : EntidadFisica(xInicial, yInicial, 40.0, 48.0, 1.0),
      vidas(3), anillos(0), enSuelo(true), mirandoDerecha(true),
      gravedad(980.0), coefFriccionActual(0.45),
      modoHiperVeloz(false), modoAcorazado(false),
      tiempoEstadoRestante(0.0), tiempoInvulnerable(0.0) {
}

PersonajeSonic::~PersonajeSonic() {
}

void PersonajeSonic::actualizarFisica(double dt) {
    if (tiempoInvulnerable > 0.0) {
        tiempoInvulnerable -= dt;
        if (tiempoInvulnerable < 0.0) tiempoInvulnerable = 0.0;
    }

    if (tiempoEstadoRestante > 0.0) {
        tiempoEstadoRestante -= dt;
        if (tiempoEstadoRestante <= 0.0) {
            tiempoEstadoRestante = 0.0;
            modoHiperVeloz = false;
            modoAcorazado = false;
            masa = 1.0;
        }
    }

    // En modo Impaciente/Hiper-Veloz la friccion de frenado baja a la mitad (derrapa mas)
    double friccionEfectiva = coefFriccionActual;
    if (modoHiperVeloz) {
        friccionEfectiva *= 0.42;
    }

    if (enSuelo && std::abs(vx) > 1.0) {
        double desaceleracion = friccionEfectiva * gravedad * dt;
        if (vx > 0.0) {
            vx -= desaceleracion;
            if (vx < 0.0) vx = 0.0;
        } else {
            vx += desaceleracion;
            if (vx > 0.0) vx = 0.0;
        }
    }

    if (!enSuelo) {
        double gravedadEfectiva = modoAcorazado ? (gravedad * 1.25) : gravedad;
        vy += gravedadEfectiva * dt;
    }

    x += vx * dt;
    y += vy * dt;
}

void PersonajeSonic::acelerarHorizontal(int direccion, double dt) {
    double aceleracion = 920.0;
    double velMaxima = 280.0;

    if (modoHiperVeloz) {
        velMaxima *= 1.80;
        // Si intenta frenar en direccion contraria mientras va hiper-veloz, le cuesta mas por inercia
        if ((direccion < 0 && vx > 40.0) || (direccion > 0 && vx < -40.0)) {
            aceleracion *= 0.55;
        } else {
            aceleracion *= 1.35;
        }
    } else if (modoAcorazado) {
        aceleracion *= 0.75;
        velMaxima *= 0.85;
    } else if (coefFriccionActual > 0.75) {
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
        double impulso = modoAcorazado ? (velocidadBase * 0.65) : velocidadBase;
        vy = -impulso;
        enSuelo = false;
    }
}

void PersonajeSonic::aterrizarEn(double alturaPlataforma) {
    y = alturaPlataforma - alto;
    vy = 0.0;
    enSuelo = true;
}

void PersonajeSonic::activarCaracteristica(int tipoEstado, double duracionSegundos) {
    modoHiperVeloz = false;
    modoAcorazado = false;
    masa = 1.0;

    if (tipoEstado == ESTADO_HIPERVELOZ) {
        modoHiperVeloz = true;
        tiempoEstadoRestante = duracionSegundos;
    } else if (tipoEstado == ESTADO_ACORAZADO) {
        modoAcorazado = true;
        masa = 3.0;
        tiempoEstadoRestante = duracionSegundos;
    }
}

void PersonajeSonic::agregarAnillo() {
    anillos++;
    if (anillos % 30 == 0 && !modoHiperVeloz) {
        activarCaracteristica(ESTADO_HIPERVELOZ, 8.0);
    }
}

bool PersonajeSonic::recibirDano() {
    if (tiempoInvulnerable > 0.0) {
        return false;
    }
    if (modoAcorazado) {
        modoAcorazado = false;
        tiempoEstadoRestante = 0.0;
        masa = 1.0;
        tiempoInvulnerable = 1.5;
        return false;
    }
    if (vidas > 0) {
        vidas--;
    }
    tiempoInvulnerable = 1.8;
    return true;
}

void PersonajeSonic::reiniciarEstado(double xInicial, double yInicial) {
    x = xInicial;
    y = yInicial;
    vx = 0.0;
    vy = 0.0;
    enSuelo = true;
    modoHiperVeloz = false;
    modoAcorazado = false;
    masa = 1.0;
    tiempoEstadoRestante = 0.0;
    tiempoInvulnerable = 0.0;
}

int PersonajeSonic::getVidas() const { return vidas; }
int PersonajeSonic::getAnillos() const { return anillos; }
bool PersonajeSonic::estaEnSuelo() const { return enSuelo; }
bool PersonajeSonic::estaMirandoDerecha() const { return mirandoDerecha; }
bool PersonajeSonic::esHiperVeloz() const { return modoHiperVeloz; }
bool PersonajeSonic::esAcorazado() const { return modoAcorazado; }
bool PersonajeSonic::esInvulnerable() const { return tiempoInvulnerable > 0.0; }
double PersonajeSonic::getTiempoEstadoRestante() const { return tiempoEstadoRestante; }
double PersonajeSonic::getCoefFriccion() const { return coefFriccionActual; }

void PersonajeSonic::setEnSuelo(bool estado) { enSuelo = estado; }
void PersonajeSonic::setCoefFriccion(double mu) {
    if (mu >= 0.0) {
        coefFriccionActual = mu;
    }
}
void PersonajeSonic::setVidas(int nuevasVidas) {
    if (nuevasVidas >= 0) {
        vidas = nuevasVidas;
    }
}
