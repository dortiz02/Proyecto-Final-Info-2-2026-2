#ifndef PERSONAJESONIC_H
#define PERSONAJESONIC_H

#include "entidadfisica.h"

class PersonajeSonic : public EntidadFisica {
private:
    int vidas;
    int anillos;
    bool enSuelo;
    bool mirandoDerecha;
    bool vistaCenital;
    bool enSpinDash;
    double tiempoSpinDash;
    double gravedad;
    double coefFriccionActual;
    double coefRestitucion;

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
    void moverCenital(int dirX, int dirY, double dt);
    void saltar(double velocidadBase = 460.0);
    void activarSpinDash(double dirX, double dirY);
    void resolverReboteMuro(double normalX, double normalY);
    void aplicarFuerzaViento(double fuerzaX, double fuerzaY, double coefArrastre, double dt);
    void aterrizarEn(double alturaPlataforma);
    void activarCaracteristica(int tipoEstado, double duracionSegundos);
    void agregarAnillo();
    bool recibirDano();
    void reiniciarEstado(double xInicial, double yInicial, bool cenital = false);

    int getVidas() const;
    int getAnillos() const;
    bool estaEnSuelo() const;
    bool estaMirandoDerecha() const;
    bool estaEnSpinDash() const;
    bool esVistaCenital() const;
    bool esHiperVeloz() const;
    bool esAcorazado() const;
    bool esInvulnerable() const;
    double getTiempoEstadoRestante() const;
    double getCoefFriccion() const;
    double getCoefRestitucion() const;

    void setEnSuelo(bool estado);
    void setVistaCenital(bool cenital);
    void setCoefFriccion(double mu);
    void setVidas(int nuevasVidas);
};

#endif
