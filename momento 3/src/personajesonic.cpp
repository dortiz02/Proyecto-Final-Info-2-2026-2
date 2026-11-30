#include "personajesonic.h"
#include <cmath>

PersonajeSonic::PersonajeSonic(double xInicial, double yInicial)
    : EntidadFisica(xInicial, yInicial, 40.0, 44.0, 1.0),
      vidas(3), anillos(0), enSuelo(true), mirandoDerecha(true),
      vistaCenital(false), enSpinDash(false), tiempoSpinDash(0.0),
      gravedad(980.0), coefFriccionActual(0.45), coefRestitucion(0.88),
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
            coefRestitucion = 0.88;
        }
    }

    if (tiempoSpinDash > 0.0) {
        tiempoSpinDash -= dt;
        if (tiempoSpinDash <= 0.0) {
            tiempoSpinDash = 0.0;
            enSpinDash = false;
        }
    }

    double friccionEfectiva = coefFriccionActual;
    if (modoHiperVeloz) {
        friccionEfectiva *= 0.42;
    }

    if (vistaCenital) {
        // En vista cenital del Nivel 2 la friccion del muelle frena suavemente en X y Y
        double factorFrenado = enSpinDash ? 0.992 : (modoHiperVeloz ? 0.96 : 0.88);
        vx *= factorFrenado;
        vy *= factorFrenado;
        if (std::abs(vx) < 2.0) vx = 0.0;
        if (std::abs(vy) < 2.0) vy = 0.0;
    } else {
        // Fisica 1 en Nivel 1: Friccion en suelo y gravedad vertical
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
    }

    x += vx * dt;
    y += vy * dt;
}

void PersonajeSonic::acelerarHorizontal(int direccion, double dt) {
    double aceleracion = 920.0;
    double velMaxima = 280.0;

    if (modoHiperVeloz) {
        velMaxima *= 1.80;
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

    if (direccion > 0) mirandoDerecha = true;
    else if (direccion < 0) mirandoDerecha = false;
}

void PersonajeSonic::moverCenital(int dirX, int dirY, double dt) {
    if (enSpinDash) {
        return;
    }
    double aceleracion = modoHiperVeloz ? 1350.0 : 980.0;
    double velMaxima = modoHiperVeloz ? 390.0 : (modoAcorazado ? 210.0 : 265.0);

    vx += dirX * aceleracion * dt;
    vy += dirY * aceleracion * dt;

    double rapidez = std::sqrt(vx * vx + vy * vy);
    if (rapidez > velMaxima) {
        vx = (vx / rapidez) * velMaxima;
        vy = (vy / rapidez) * velMaxima;
    }
    if (dirX > 0) mirandoDerecha = true;
    else if (dirX < 0) mirandoDerecha = false;
}

void PersonajeSonic::saltar(double velocidadBase) {
    if (!vistaCenital && enSuelo) {
        double impulso = modoAcorazado ? (velocidadBase * 0.65) : velocidadBase;
        vy = -impulso;
        enSuelo = false;
    }
}

void PersonajeSonic::activarSpinDash(double dirX, double dirY) {
    double mag = std::sqrt(dirX * dirX + dirY * dirY);
    if (mag < 0.01) {
        dirX = mirandoDerecha ? 1.0 : -1.0;
        dirY = -0.35;
        mag = std::sqrt(dirX * dirX + dirY * dirY);
    }
    double rapidezImpulso = modoHiperVeloz ? 560.0 : 460.0;
    vx = (dirX / mag) * rapidezImpulso;
    vy = (dirY / mag) * rapidezImpulso;
    enSpinDash = true;
    tiempoSpinDash = 2.4;
}

void PersonajeSonic::resolverReboteMuro(double normalX, double normalY) {
    // Fisica 3: Colision bidimensional con coeficiente de restitucion e
    double prodPunto = vx * normalX + vy * normalY;
    if (prodPunto < 0.0) {
        double e = modoAcorazado ? 0.60 : coefRestitucion;
        vx = vx - (1.0 + e) * prodPunto * normalX;
        vy = vy - (1.0 + e) * prodPunto * normalY;
    }
}

void PersonajeSonic::aplicarFuerzaViento(double fuerzaX, double fuerzaY, double coefArrastre, double dt) {
    // Fisica 3: Aceleracion por fuerza de viento y arrastre viscoso a = (F_viento - b * v) / m
    if (modoAcorazado) {
        // Ventaja de Acorazado: su masa triplicada resiste casi todo el empuje del viento
        fuerzaX *= 0.25;
        fuerzaY *= 0.25;
    }
    double ax = (fuerzaX - coefArrastre * vx) / masa;
    double ay = (fuerzaY - coefArrastre * vy) / masa;
    vx += ax * dt;
    vy += ay * dt;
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
    coefRestitucion = 0.88;

    if (tipoEstado == ESTADO_HIPERVELOZ) {
        modoHiperVeloz = true;
        tiempoEstadoRestante = duracionSegundos;
    } else if (tipoEstado == ESTADO_ACORAZADO) {
        modoAcorazado = true;
        masa = 3.0;
        coefRestitucion = 0.60;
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

void PersonajeSonic::reiniciarEstado(double xInicial, double yInicial, bool cenital) {
    x = xInicial;
    y = yInicial;
    vx = 0.0;
    vy = 0.0;
    vistaCenital = cenital;
    enSuelo = !cenital;
    enSpinDash = false;
    tiempoSpinDash = 0.0;
    modoHiperVeloz = false;
    modoAcorazado = false;
    masa = 1.0;
    coefRestitucion = 0.88;
    tiempoEstadoRestante = 0.0;
    tiempoInvulnerable = 0.0;
}

int PersonajeSonic::getVidas() const { return vidas; }
int PersonajeSonic::getAnillos() const { return anillos; }
bool PersonajeSonic::estaEnSuelo() const { return enSuelo; }
bool PersonajeSonic::estaMirandoDerecha() const { return mirandoDerecha; }
bool PersonajeSonic::estaEnSpinDash() const { return enSpinDash; }
bool PersonajeSonic::esVistaCenital() const { return vistaCenital; }
bool PersonajeSonic::esHiperVeloz() const { return modoHiperVeloz; }
bool PersonajeSonic::esAcorazado() const { return modoAcorazado; }
bool PersonajeSonic::esInvulnerable() const { return tiempoInvulnerable > 0.0; }
double PersonajeSonic::getTiempoEstadoRestante() const { return tiempoEstadoRestante; }
double PersonajeSonic::getCoefFriccion() const { return coefFriccionActual; }
double PersonajeSonic::getCoefRestitucion() const { return coefRestitucion; }

void PersonajeSonic::setEnSuelo(bool estado) { enSuelo = estado; }
void PersonajeSonic::setVistaCenital(bool cenital) { vistaCenital = cenital; }
void PersonajeSonic::setCoefFriccion(double mu) {
    if (mu >= 0.0) coefFriccionActual = mu;
}
void PersonajeSonic::setVidas(int nuevasVidas) {
    if (nuevasVidas >= 0) vidas = nuevasVidas;
}
