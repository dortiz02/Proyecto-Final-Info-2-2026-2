#ifndef PERSONAJESONIC_H
#define PERSONAJESONIC_H

#include "entidadfisica.h"

class PersonajeSonic : public EntidadFisica {
private:
    int vidas;
    int anillos;
    bool enSuelo;
    bool mirandoDerecha;
    double gravedad;
    double coefFriccionActual;

public:
    PersonajeSonic(double xInicial = 60.0, double yInicial = 360.0);
    virtual ~PersonajeSonic();

    virtual void actualizarFisica(double dt) override;

    void acelerarHorizontal(int direccion, double dt);
    void saltar(double velocidadBase = 460.0);
    void aterrizarEn(double alturaPlataforma);
    void agregarAnillo();
    void recibirDano();

    int getVidas() const;
    int getAnillos() const;
    bool estaEnSuelo() const;
    bool estaMirandoDerecha() const;
    double getCoefFriccion() const;

    void setEnSuelo(bool estado);
    void setCoefFriccion(double mu);
};

#endif
