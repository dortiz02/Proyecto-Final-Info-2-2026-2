#ifndef AGENTEARTILLERO_H
#define AGENTEARTILLERO_H

#include "entidadfisica.h"
#include "personajesonic.h"
#include "proyectilmortero.h"
#include <deque>
#include <map>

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
    double enfriamientoGolpe;

    int capacidadVentana;
    std::deque<int> historialEsquives;
    std::map<int, int> frecuenciaDirecciones;
    double pesosPrediccion[5];

    void recalcularPesosAdaptativos();

public:
    static const int DIR_QUIETO = 0;
    static const int DIR_NORTE = 1;
    static const int DIR_SUR = 2;
    static const int DIR_ESTE = 3;
    static const int DIR_OESTE = 4;

    AgenteArtillero(double x, double y, int ventanaMemoria = 6);
    virtual ~AgenteArtillero();

    virtual void actualizarFisica(double dt) override;

    // 1. Percepcion
    void percibir(const PersonajeSonic& sonic);
    // 2. Razonamiento
    void razonar(double tiempoVueloEstimado);
    // 3. Accion
    ProyectilMortero* actuar(double tiempoVueloEstimado);
    // 4. Aprendizaje
    void aprender(int direccionRealEsquive);

    int obtenerDireccionMasProbable() const;
    double obtenerPesoDireccion(int dir) const;
    int getCuadranteDetectado() const;
    int getResistenciaBlindaje() const;
    double getObjetivoPredichoX() const;
    double getObjetivoPredichoY() const;
    bool recibirImpactoSonic();
    void configurarVentanaMemoria(int ventana);
};

#endif
