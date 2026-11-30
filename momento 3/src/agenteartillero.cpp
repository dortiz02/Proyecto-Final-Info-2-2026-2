#include "agenteartillero.h"

AgenteArtillero::AgenteArtillero(double x, double y)
    : EntidadFisica(x, y, 76.0, 64.0, 50.0),
      posPercibidaX(x), posPercibidaY(y + 180.0),
      velPercibidaX(0.0), velPercibidaY(0.0),
      cuadranteDetectado(0), resistenciaBlindaje(5) {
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

    // Dividimos el muelle en 4 cuadrantes para el analisis espacial del agente
    bool derecha = (posPercibidaX >= 480.0);
    bool abajo = (posPercibidaY >= 320.0);
    if (!derecha && !abajo) cuadranteDetectado = 1;
    else if (derecha && !abajo) cuadranteDetectado = 2;
    else if (!derecha && abajo) cuadranteDetectado = 3;
    else cuadranteDetectado = 4;
}

int AgenteArtillero::getCuadranteDetectado() const { return cuadranteDetectado; }
int AgenteArtillero::getResistenciaBlindaje() const { return resistenciaBlindaje; }
void AgenteArtillero::recibirImpactoSonic() {
    if (resistenciaBlindaje > 0) {
        resistenciaBlindaje--;
    }
}
