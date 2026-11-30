#include "torretelegrafo.h"
#include <cmath>

TorreTelegrafo::TorreTelegrafo(int id, double x, double y)
    : EntidadFisica(x, y, 44.0, 44.0, 10.0),
      idTorre(id), activada(false), pulsoVisual(0.0) {
}

TorreTelegrafo::~TorreTelegrafo() {
}

void TorreTelegrafo::actualizarFisica(double dt) {
    if (activada) {
        pulsoVisual += dt * 4.0;
    }
}

bool TorreTelegrafo::recibirImpactoSpinDash(bool enSpinDash) {
    if (!activada && enSpinDash) {
        activada = true;
        return true;
    }
    return false;
}

bool TorreTelegrafo::estaActivada() const { return activada; }
int TorreTelegrafo::getIdTorre() const { return idTorre; }
double TorreTelegrafo::getPulsoVisual() const { return pulsoVisual; }
