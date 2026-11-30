#ifndef AGENTEARTILLERO_H
#define AGENTEARTILLERO_H

#include "entidadfisica.h"
#include "personajesonic.h"
#include "proyectilmortero.h"

class AgenteArtillero : public EntidadFisica {
private:
    double posPercibidaX;
    double posPercibidaY;
    double velPercibidaX;
    double velPercibidaY;
    int cuadranteDetectado;
    int resistenciaBlindaje;

public:
    AgenteArtillero(double x, double y);
    virtual ~AgenteArtillero();

    virtual void actualizarFisica(double dt) override;

    // 1. Percepcion
    void percibir(const PersonajeSonic& sonic);

    int getCuadranteDetectado() const;
    int getResistenciaBlindaje() const;
    void recibirImpactoSonic();
};

#endif
