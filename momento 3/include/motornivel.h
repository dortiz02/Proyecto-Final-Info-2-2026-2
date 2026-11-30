#ifndef MOTORNIVEL_H
#define MOTORNIVEL_H

#include "entidadfisica.h"
#include "personajesonic.h"
#include "obstaculopendulo.h"
#include "itemrecolectable.h"
#include "torretelegrafo.h"
#include "proyectilmortero.h"
#include "agenteartillero.h"
#include <vector>

class PlataformaTerreno {
public:
    double x;
    double y;
    double ancho;
    double alto;
    int tipoTerreno; // 0: tierra, 1: riel metalico, 2: pantano lodo, 3: muro rebote

    PlataformaTerreno(double x = 0, double y = 0, double w = 100, double h = 20, int tipo = 0)
        : x(x), y(y), ancho(w), alto(h), tipoTerreno(tipo) {}
};

class MotorNivel {
private:
    int nivelActual;
    int dificultad;
    double tiempoRestante;
    int fragmentosRecolectados;
    int fragmentosMeta;
    bool victoria;
    bool derrota;

    PersonajeSonic* sonic;
    AgenteArtillero* agenteNaval;
    std::vector<PlataformaTerreno> plataformas;
    std::vector<ObstaculoPendulo*> pendulos;
    std::vector<ItemRecolectable*> items;
    std::vector<TorreTelegrafo*> torres;
    std::vector<ProyectilMortero*> proyectiles;

    void construirNivel1();
    void actualizarNivel1(double dt);

public:
    static const int DIFICULTAD_CADETE = 0;
    static const int DIFICULTAD_VETERANO = 1;

    MotorNivel();
    ~MotorNivel();

    void liberarMemoriaNivel();
    void iniciarNivel(int numeroNivel, int nivelDificultad);
    void actualizar(double dt);

    PersonajeSonic* getSonic() const;
    AgenteArtillero* getAgenteNaval() const;
    const std::vector<PlataformaTerreno>& getPlataformas() const;
    const std::vector<ObstaculoPendulo*>& getPendulos() const;
    const std::vector<ItemRecolectable*>& getItems() const;
    const std::vector<TorreTelegrafo*>& getTorres() const;
    const std::vector<ProyectilMortero*>& getProyectiles() const;

    int getNivelActual() const;
    int getDificultad() const;
    double getTiempoRestante() const;
    int getFragmentosRecolectados() const;
    int getFragmentosMeta() const;
    bool esVictoria() const;
    bool esDerrota() const;
};

#endif
