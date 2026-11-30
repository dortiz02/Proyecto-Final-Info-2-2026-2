#include "itemrecolectable.h"
#include <cmath>

ItemRecolectable::ItemRecolectable(double x, double y, int tipo)
    : EntidadFisica(x, y, 26.0, 26.0, 0.5),
      tipoItem(tipo), yBase(y), tiempoFlotacion(0.0) {
}

ItemRecolectable::~ItemRecolectable() {
}

void ItemRecolectable::actualizarFisica(double dt) {
    if (!activa) {
        return;
    }
    tiempoFlotacion += dt * 3.5;
    y = yBase + 4.0 * std::sin(tiempoFlotacion);
}

void ItemRecolectable::aplicarEfecto(PersonajeSonic& sonic) {
    if (!activa) {
        return;
    }
    if (tipoItem == TIPO_ANILLO) {
        sonic.agregarAnillo();
    } else if (tipoItem == TIPO_CHILIDOG_VELOZ) {
        sonic.activarCaracteristica(PersonajeSonic::ESTADO_HIPERVELOZ, 8.0);
    } else if (tipoItem == TIPO_BLINDAJE_PESADO) {
        sonic.activarCaracteristica(PersonajeSonic::ESTADO_ACORAZADO, 10.0);
    }
    activa = false;
}

int ItemRecolectable::getTipoItem() const {
    return tipoItem;
}
