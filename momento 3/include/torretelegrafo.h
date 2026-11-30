#ifndef TORRETELEGRAFO_H
#define TORRETELEGRAFO_H

#include "entidadfisica.h"

class TorreTelegrafo : public EntidadFisica {
private:
    int idTorre;
    bool activada;
    double pulsoVisual;

public:
    TorreTelegrafo(int id, double x, double y);
    virtual ~TorreTelegrafo();

    virtual void actualizarFisica(double dt) override;

    bool recibirImpactoSpinDash(bool enSpinDash);
    bool estaActivada() const;
    int getIdTorre() const;
    double getPulsoVisual() const;
};

#endif
