#include "agenteartillero.h"

AgenteArtillero::AgenteArtillero(double x, double y)
    : EntidadFisica(x, y, 76.0, 64.0, 50.0),
      posPercibidaX(x), posPercibidaY(y + 180.0),
      velPercibidaX(0.0), velPercibidaY(0.0),
      cuadranteDetectado(0), objetivoPredichoX(x), objetivoPredichoY(y + 180.0),
      resistenciaBlindaje(5) {
}

AgenteArtillero::~AgenteArtillero() {
}

void AgenteArtillero::actualizarFisica(double dt) {
    (void)dt;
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
    // Proyeccion cinematica hacia adelante segun la velocidad percibida
    objetivoPredichoX = posPercibidaX + velPercibidaX * tiempoVueloEstimado * 0.55;
    objetivoPredichoY = posPercibidaY + velPercibidaY * tiempoVueloEstimado * 0.55;

    // Limitar objetivo dentro de la explanada del muelle de Colon
    if (objetivoPredichoX < 130.0) objetivoPredichoX = 130.0;
    if (objetivoPredichoX > 830.0) objetivoPredichoX = 830.0;
    if (objetivoPredichoY < 190.0) objetivoPredichoY = 190.0;
    if (objetivoPredichoY > 470.0) objetivoPredichoY = 470.0;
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

int AgenteArtillero::getCuadranteDetectado() const { return cuadranteDetectado; }
int AgenteArtillero::getResistenciaBlindaje() const { return resistenciaBlindaje; }
double AgenteArtillero::getObjetivoPredichoX() const { return objetivoPredichoX; }
double AgenteArtillero::getObjetivoPredichoY() const { return objetivoPredichoY; }
void AgenteArtillero::recibirImpactoSonic() {
    if (resistenciaBlindaje > 0) {
        resistenciaBlindaje--;
    }
}
