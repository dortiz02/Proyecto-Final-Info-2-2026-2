#include "proyectilmortero.h"
#include <cmath>

ProyectilMortero::ProyectilMortero(double x0, double y0, double vx0, double vy0, double vz0)
    : EntidadFisica(x0, y0, 24.0, 24.0, 2.0),
      alturaZ(12.0), alturaMaxima(180.0), vz(vz0), gravedadZ(320.0),
      radioImpacto(42.0), tiempoExplosion(0.0), haImpactado(false) {
    vx = vx0;
    vy = vy0;
}

ProyectilMortero::~ProyectilMortero() {
}

void ProyectilMortero::actualizarFisica(double dt) {
    if (!activa) {
        return;
    }
    if (haImpactado) {
        tiempoExplosion += dt;
        if (tiempoExplosion >= 0.35) {
            activa = false;
        }
        return;
    }

    x += vx * dt;
    y += vy * dt;
    vz -= gravedadZ * dt;
    alturaZ += vz * dt;
    if (alturaZ > alturaMaxima) {
        alturaMaxima = alturaZ;
    }

    if (alturaZ <= 0.0) {
        alturaZ = 0.0;
        haImpactado = true;
    }
}

double ProyectilMortero::calcularRadioSombra() const {
    double proporcion = 1.0 - (alturaZ / (alturaMaxima + 1.0));
    if (proporcion < 0.25) proporcion = 0.25;
    if (proporcion > 1.0) proporcion = 1.0;
    return radioImpacto * proporcion;
}

bool ProyectilMortero::afectaPunto(double px, double py) const {
    double cx = x + ancho * 0.5;
    double cy = y + alto * 0.5;
    double dx = px - cx;
    double dy = py - cy;
    return std::sqrt(dx * dx + dy * dy) <= radioImpacto;
}

double ProyectilMortero::getAlturaZ() const { return alturaZ; }
double ProyectilMortero::getRadioImpacto() const { return radioImpacto; }
bool ProyectilMortero::verificarImpactoEnMuelle() const { return haImpactado; }
bool ProyectilMortero::explosionReciente() const { return haImpactado && tiempoExplosion < 0.1; }
