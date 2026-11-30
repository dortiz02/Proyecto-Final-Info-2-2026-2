#include "proyectilmortero.h"

ProyectilMortero::ProyectilMortero(double x0, double y0, double vx0, double vy0, double vz0)
    : EntidadFisica(x0, y0, 24.0, 24.0, 2.0),
      alturaZ(10.0), vz(vz0), gravedadZ(320.0), haImpactado(false) {
    vx = vx0;
    vy = vy0;
}

ProyectilMortero::~ProyectilMortero() {
}

void ProyectilMortero::actualizarFisica(double dt) {
    if (!activa || haImpactado) {
        return;
    }
    x += vx * dt;
    y += vy * dt;
    vz -= gravedadZ * dt;
    alturaZ += vz * dt;

    if (alturaZ <= 0.0) {
        alturaZ = 0.0;
        haImpactado = true;
    }
}

double ProyectilMortero::getAlturaZ() const { return alturaZ; }
bool ProyectilMortero::verificarImpactoEnMuelle() const { return haImpactado; }
