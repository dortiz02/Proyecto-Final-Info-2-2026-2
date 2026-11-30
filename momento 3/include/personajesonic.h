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

    bool modoHiperVeloz;
    bool modoAcorazado;
    double tiempoEstadoRestante;
    double tiempoInvulnerable;

public:
    static const int ESTADO_NORMAL = 0;
    static const int ESTADO_HIPERVELOZ = 1;
    static const int ESTADO_ACORAZADO = 2;

    PersonajeSonic(double xInicial = 60.0, double yInicial = 360.0);
    virtual ~PersonajeSonic();

    virtual void actualizarFisica(double dt) override;

    void acelerarHorizontal(int direccion, double dt);
    void saltar(double velocidadBase = 460.0);
    void aterrizarEn(double alturaPlataforma);
    void activarCaracteristica(int tipoEstado, double duracionSegundos);
    void agregarAnillo();
    bool recibirDano();
    void reiniciarEstado(double xInicial, double yInicial);

    int getVidas() const;
    int getAnillos() const;
    bool estaEnSuelo() const;
    bool estaMirandoDerecha() const;
    bool esHiperVeloz() const;
    bool esAcorazado() const;
    bool esInvulnerable() const;
    double getTiempoEstadoRestante() const;
    double getCoefFriccion() const;

    void setEnSuelo(bool estado);
    void setCoefFriccion(double mu);
    void setVidas(int nuevasVidas);
};

#endif
