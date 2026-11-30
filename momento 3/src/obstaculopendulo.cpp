#include "obstaculopendulo.h"
#include <cmath>

ObstaculoPendulo::ObstaculoPendulo(double px, double py, double longitud, double anguloMax)
    : EntidadFisica(px, py + longitud, 36.0, 36.0, 5.0),
      pivoteX(px), pivoteY(py), longitudCuerda(longitud),
      anguloMaximo(anguloMax), anguloActual(anguloMax), tiempoAcumulado(0.0) {
}

ObstaculoPendulo::~ObstaculoPendulo() {
}

void ObstaculoPendulo::actualizarFisica(double dt) {
    tiempoAcumulado += dt;
    x = pivoteX - ancho * 0.5;
    y = pivoteY + longitudCuerda - alto * 0.5;
}

double ObstaculoPendulo::getPivoteX() const { return pivoteX; }
double ObstaculoPendulo::getPivoteY() const { return pivoteY; }
double ObstaculoPendulo::getLongitudCuerda() const { return longitudCuerda; }
double ObstaculoPendulo::getAnguloActual() const { return anguloActual; }
