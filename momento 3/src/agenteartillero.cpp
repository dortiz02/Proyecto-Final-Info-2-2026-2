#include "agenteartillero.h"
#include <cmath>

AgenteArtillero::AgenteArtillero(double x, double y, int ventanaMemoria)
    : EntidadFisica(x, y, 76.0, 64.0, 50.0),
      posPercibidaX(x), posPercibidaY(y + 180.0),
      velPercibidaX(0.0), velPercibidaY(0.0),
      cuadranteDetectado(0), objetivoPredichoX(x), objetivoPredichoY(y + 180.0),
      resistenciaBlindaje(5), enfriamientoGolpe(0.0),
      capacidadVentana(ventanaMemoria > 1 ? ventanaMemoria : 6) {
    for (int d = 0; d < 5; d++) {
        frecuenciaDirecciones[d] = 1;
        pesosPrediccion[d] = 0.20;
    }
}

AgenteArtillero::~AgenteArtillero() {
}

void AgenteArtillero::actualizarFisica(double dt) {
    if (enfriamientoGolpe > 0.0) {
        enfriamientoGolpe -= dt;
        if (enfriamientoGolpe < 0.0) enfriamientoGolpe = 0.0;
    }
}

void AgenteArtillero::percibir(const PersonajeSonic& sonic) {
    posPercibidaX = sonic.getX() + sonic.getAncho() * 0.5;
    posPercibidaY = sonic.getY() + sonic.getAlto() * 0.5;
    velPercibidaX = sonic.getVx();
    velPercibidaY = sonic.getVy();

    bool derecha = (posPercibidaX >= 480.0);
    bool abajo = (posPercibidaY >= 320.0);
    if (!derecha && !abajo) cuadranteDetectado = 1;
    else if (derecha && !abajo) cuadranteDetectado = 2;
    else if (!derecha && abajo) cuadranteDetectado = 3;
    else cuadranteDetectado = 4;
}

void AgenteArtillero::razonar(double tiempoVueloEstimado) {
    // 1. Prediccion cinematica base
    double predX = posPercibidaX + velPercibidaX * tiempoVueloEstimado * 0.45;
    double predY = posPercibidaY + velPercibidaY * tiempoVueloEstimado * 0.45;

    // 2. Correccion aprendida segun el habito historico de esquive del jugador
    int dirPreferida = obtenerDireccionMasProbable();
    double confianza = pesosPrediccion[dirPreferida];
    double desplazamientoAprendido = 95.0 * confianza;

    if (dirPreferida == DIR_ESTE) {
        predX += desplazamientoAprendido;
    } else if (dirPreferida == DIR_OESTE) {
        predX -= desplazamientoAprendido;
    } else if (dirPreferida == DIR_SUR) {
        predY += desplazamientoAprendido;
    } else if (dirPreferida == DIR_NORTE) {
        predY -= desplazamientoAprendido;
    }

    if (predX < 130.0) predX = 130.0;
    if (predX > 830.0) predX = 830.0;
    if (predY < 190.0) predY = 190.0;
    if (predY > 470.0) predY = 470.0;

    objetivoPredichoX = predX;
    objetivoPredichoY = predY;
}

ProyectilMortero* AgenteArtillero::actuar(double tiempoVueloEstimado) {
    if (tiempoVueloEstimado <= 0.1) {
        tiempoVueloEstimado = 1.2;
    }
    double origenX = x + ancho * 0.5 - 12.0;
    double origenY = y + alto - 10.0;

    double vx0 = (objetivoPredichoX - origenX) / tiempoVueloEstimado;
    double vy0 = (objetivoPredichoY - origenY) / tiempoVueloEstimado;
    double vz0 = 0.5 * 320.0 * tiempoVueloEstimado;

    return new ProyectilMortero(origenX, origenY, vx0, vy0, vz0);
}

void AgenteArtillero::aprender(int direccionRealEsquive) {
    if (direccionRealEsquive < 0 || direccionRealEsquive > 4) {
        return;
    }
    // Insertamos la nueva maniobra en la cola FIFO (std::deque)
    historialEsquives.push_back(direccionRealEsquive);
    frecuenciaDirecciones[direccionRealEsquive]++;

    // Si supera la ventana de memoria, olvidamos la maniobra mas antigua en O(1)
    if ((int)historialEsquives.size() > capacidadVentana) {
        int antigua = historialEsquives.front();
        historialEsquives.pop_front();
        if (frecuenciaDirecciones[antigua] > 1) {
            frecuenciaDirecciones[antigua]--;
        }
    }
    recalcularPesosAdaptativos();
}

void AgenteArtillero::recalcularPesosAdaptativos() {
    int sumaTotal = 0;
    for (std::map<int, int>::const_iterator it = frecuenciaDirecciones.begin(); it != frecuenciaDirecciones.end(); ++it) {
        sumaTotal += it->second;
    }
    if (sumaTotal <= 0) sumaTotal = 1;

    for (int d = 0; d < 5; d++) {
        pesosPrediccion[d] = (double)frecuenciaDirecciones[d] / (double)sumaTotal;
    }
}

int AgenteArtillero::obtenerDireccionMasProbable() const {
    int mejorDir = DIR_QUIETO;
    double mejorPeso = -1.0;
    for (int d = 0; d < 5; d++) {
        if (pesosPrediccion[d] > mejorPeso) {
            mejorPeso = pesosPrediccion[d];
            mejorDir = d;
        }
    }
    return mejorDir;
}

double AgenteArtillero::obtenerPesoDireccion(int dir) const {
    if (dir < 0 || dir > 4) return 0.0;
    return pesosPrediccion[dir];
}

int AgenteArtillero::getCuadranteDetectado() const { return cuadranteDetectado; }
int AgenteArtillero::getResistenciaBlindaje() const { return resistenciaBlindaje; }
double AgenteArtillero::getObjetivoPredichoX() const { return objetivoPredichoX; }
double AgenteArtillero::getObjetivoPredichoY() const { return objetivoPredichoY; }

bool AgenteArtillero::recibirImpactoSonic() {
    if (enfriamientoGolpe > 0.0 || resistenciaBlindaje <= 0) {
        return false;
    }
    resistenciaBlindaje--;
    enfriamientoGolpe = 1.0;
    return true;
}

void AgenteArtillero::configurarVentanaMemoria(int ventana) {
    if (ventana > 1) {
        capacidadVentana = ventana;
    }
}
