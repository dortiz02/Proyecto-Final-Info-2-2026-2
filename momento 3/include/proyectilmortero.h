#ifndef PROYECTILMORTERO_H
#define PROYECTILMORTERO_H

#include "entidadfisica.h"

class ProyectilMortero : public EntidadFisica {
private:
    double alturaZ;
    double vz;
    double gravedadZ;
    bool haImpactado;

public:
    ProyectilMortero(double x0, double y0, double vx0, double vy0, double vz0);
    virtual ~ProyectilMortero();

    virtual void actualizarFisica(double dt) override;

    double getAlturaZ() const;
    bool verificarImpactoEnMuelle() const;
};

#endif
