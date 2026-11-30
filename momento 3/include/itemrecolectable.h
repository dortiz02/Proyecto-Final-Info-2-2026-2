#ifndef ITEMRECOLECTABLE_H
#define ITEMRECOLECTABLE_H

#include "entidadfisica.h"
#include "personajesonic.h"

class ItemRecolectable : public EntidadFisica {
private:
    int tipoItem;
    double yBase;
    double tiempoFlotacion;

public:
    static const int TIPO_ANILLO = 0;
    static const int TIPO_TELEGRAMA = 1;
    static const int TIPO_CHILIDOG_VELOZ = 2;
    static const int TIPO_BLINDAJE_PESADO = 3;

    ItemRecolectable(double x, double y, int tipo);
    virtual ~ItemRecolectable();

    virtual void actualizarFisica(double dt) override;

    void aplicarEfecto(PersonajeSonic& sonic);
    int getTipoItem() const;
};

#endif
