#include "motornivel.h"

MotorNivel::MotorNivel()
    : nivelActual(1), dificultad(DIFICULTAD_CADETE),
      tiempoRestante(90.0), fragmentosRecolectados(0), fragmentosMeta(5),
      victoria(false), derrota(false), sonic(nullptr), agenteNaval(nullptr) {
    sonic = new PersonajeSonic(60.0, 360.0);
}

MotorNivel::~MotorNivel() {
    liberarMemoriaNivel();
    delete sonic;
}

void MotorNivel::liberarMemoriaNivel() {
    for (size_t i = 0; i < pendulos.size(); i++) {
        delete pendulos[i];
    }
    pendulos.clear();

    for (size_t i = 0; i < items.size(); i++) {
        delete items[i];
    }
    items.clear();

    for (size_t i = 0; i < torres.size(); i++) {
        delete torres[i];
    }
    torres.clear();

    for (size_t i = 0; i < proyectiles.size(); i++) {
        delete proyectiles[i];
    }
    proyectiles.clear();

    if (agenteNaval != nullptr) {
        delete agenteNaval;
        agenteNaval = nullptr;
    }
    plataformas.clear();
}

void MotorNivel::iniciarNivel(int numeroNivel, int nivelDificultad) {
    liberarMemoriaNivel();
    nivelActual = numeroNivel;
    dificultad = nivelDificultad;
    victoria = false;
    derrota = false;
    fragmentosRecolectados = 0;
}

void MotorNivel::actualizar(double dt) {
    if (victoria || derrota) {
        return;
    }
    sonic->actualizarFisica(dt);
}

PersonajeSonic* MotorNivel::getSonic() const { return sonic; }
AgenteArtillero* MotorNivel::getAgenteNaval() const { return agenteNaval; }
const std::vector<PlataformaTerreno>& MotorNivel::getPlataformas() const { return plataformas; }
const std::vector<ObstaculoPendulo*>& MotorNivel::getPendulos() const { return pendulos; }
const std::vector<ItemRecolectable*>& MotorNivel::getItems() const { return items; }
const std::vector<TorreTelegrafo*>& MotorNivel::getTorres() const { return torres; }
const std::vector<ProyectilMortero*>& MotorNivel::getProyectiles() const { return proyectiles; }

int MotorNivel::getNivelActual() const { return nivelActual; }
int MotorNivel::getDificultad() const { return dificultad; }
double MotorNivel::getTiempoRestante() const { return tiempoRestante; }
int MotorNivel::getFragmentosRecolectados() const { return fragmentosRecolectados; }
int MotorNivel::getFragmentosMeta() const { return fragmentosMeta; }
bool MotorNivel::esVictoria() const { return victoria; }
bool MotorNivel::esDerrota() const { return derrota; }
