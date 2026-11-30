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
    double objetivoPredichoX;
    double objetivoPredichoY;
    int resistenciaBlindaje;

public:
    AgenteArtillero(double x, double y);
    virtual ~AgenteArtillero();

    virtual void actualizarFisica(double dt) override;

    // 1. Percepcion
    void percibir(const PersonajeSonic& sonic);
    // 2. Razonamiento
    void razonar(double tiempoVueloEstimado);
    // 3. Accion
    ProyectilMortero* actuar(double tiempoVueloEstimado);

    int getCuadranteDetectado() const;
    int getResistenciaBlindaje() const;
    double getObjetivoPredichoX() const;
    double getObjetivoPredichoY() const;
    void recibirImpactoSonic();
};

#endif
