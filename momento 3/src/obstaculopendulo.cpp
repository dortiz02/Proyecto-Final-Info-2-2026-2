#include "obstaculopendulo.h"
#include "excepcionjuego.h"
#include <cmath>

ObstaculoPendulo::ObstaculoPendulo(double px, double py, double longitud, double anguloMax, double fase0)
    : EntidadFisica(px, py + longitud, 38.0, 38.0, 5.0),
      pivoteX(px), pivoteY(py), longitudCuerda(longitud),
      anguloMaximo(anguloMax), anguloActual(anguloMax),
      faseInicial(fase0), gravedad(480.0), tiempoAcumulado(0.0) {
    if (longitud <= 10.0) {
        throw ExcepcionJuego("La longitud del pendulo debe ser mayor a 10 px", ExcepcionJuego::ERR_PARAMETRO_FISICO);
    }
    actualizarFisica(0.0);
}

ObstaculoPendulo::~ObstaculoPendulo() {
}

void ObstaculoPendulo::actualizarFisica(double dt) {
    tiempoAcumulado += dt;
    // Fisica 2: Movimiento armonico simple de pendulo: theta(t) = theta_max * cos(sqrt(g / L) * t + fase0)
    double omega = std::sqrt(gravedad / longitudCuerda);
    anguloActual = anguloMaximo * std::cos(omega * tiempoAcumulado + faseInicial);

    double centroX = pivoteX + longitudCuerda * std::sin(anguloActual);
    double centroY = pivoteY + longitudCuerda * std::cos(anguloActual);

    vx = -longitudCuerda * omega * anguloMaximo * std::sin(omega * tiempoAcumulado + faseInicial) * std::cos(anguloActual);
    vy = longitudCuerda * omega * anguloMaximo * std::sin(omega * tiempoAcumulado + faseInicial) * std::sin(anguloActual);

    x = centroX - ancho * 0.5;
    y = centroY - alto * 0.5;
}

double ObstaculoPendulo::getPivoteX() const { return pivoteX; }
double ObstaculoPendulo::getPivoteY() const { return pivoteY; }
double ObstaculoPendulo::getLongitudCuerda() const { return longitudCuerda; }
double ObstaculoPendulo::getAnguloActual() const { return anguloActual; }
void ObstaculoPendulo::setGravedad(double g) {
    if (g > 0.0) {
        gravedad = g;
    }
}
