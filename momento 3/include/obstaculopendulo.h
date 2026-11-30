#ifndef OBSTACULOPENDULO_H
#define OBSTACULOPENDULO_H

#include "entidadfisica.h"

class ObstaculoPendulo : public EntidadFisica {
private:
    double pivoteX;
    double pivoteY;
    double longitudCuerda;
    double anguloMaximo;
    double anguloActual;
    double faseInicial;
    double gravedad;
    double tiempoAcumulado;

public:
    ObstaculoPendulo(double px, double py, double longitud, double anguloMax, double fase0 = 0.0);
    virtual ~ObstaculoPendulo();

    virtual void actualizarFisica(double dt) override;

    double getPivoteX() const;
    double getPivoteY() const;
    double getLongitudCuerda() const;
    double getAnguloActual() const;
    void setGravedad(double g);
};

#endif
