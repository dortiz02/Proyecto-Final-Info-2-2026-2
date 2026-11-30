#ifndef PROYECTILMORTERO_H
#define PROYECTILMORTERO_H

#include "entidadfisica.h"

class ProyectilMortero : public EntidadFisica {
private:
    double alturaZ;
    double alturaMaxima;
    double vz;
    double gravedadZ;
    double radioImpacto;
    double tiempoExplosion;
    bool haImpactado;

public:
    ProyectilMortero(double x0, double y0, double vx0, double vy0, double vz0);
    virtual ~ProyectilMortero();

    virtual void actualizarFisica(double dt) override;

    double calcularRadioSombra() const;
    bool afectaPunto(double px, double py) const;
    double getAlturaZ() const;
    double getRadioImpacto() const;
    bool verificarImpactoEnMuelle() const;
    bool explosionReciente() const;
};

#endif
