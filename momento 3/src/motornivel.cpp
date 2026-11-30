#include "motornivel.h"
#include <cmath>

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
    for (size_t i = 0; i < pendulos.size(); i++) delete pendulos[i];
    pendulos.clear();

    for (size_t i = 0; i < items.size(); i++) delete items[i];
    items.clear();

    for (size_t i = 0; i < torres.size(); i++) delete torres[i];
    torres.clear();

    for (size_t i = 0; i < proyectiles.size(); i++) delete proyectiles[i];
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
    sonic->setVidas(3);

    if (nivelActual == 1) {
        construirNivel1();
    }
}

void MotorNivel::construirNivel1() {
    tiempoRestante = 90.0;
    fragmentosMeta = 5;
    sonic->reiniciarEstado(60.0, 370.0, false);

    // Suelo principal y tramos de pantano del Darien y Corte de Culebra (longitud 2600 px)
    plataformas.push_back(PlataformaTerreno(0.0, 440.0, 460.0, 80.0, 0));
    plataformas.push_back(PlataformaTerreno(460.0, 448.0, 200.0, 72.0, 2)); // Pantano de lodo 1
    plataformas.push_back(PlataformaTerreno(660.0, 440.0, 440.0, 80.0, 0));
    // Abismo de excavacion entre 1100 y 1240
    plataformas.push_back(PlataformaTerreno(1240.0, 440.0, 460.0, 80.0, 0));
    plataformas.push_back(PlataformaTerreno(1700.0, 448.0, 220.0, 72.0, 2)); // Pantano de lodo 2
    plataformas.push_back(PlataformaTerreno(1920.0, 440.0, 750.0, 80.0, 0));

    // Rieles elevados del ferrocarril frances
    plataformas.push_back(PlataformaTerreno(260.0, 330.0, 170.0, 18.0, 1));
    plataformas.push_back(PlataformaTerreno(500.0, 270.0, 180.0, 18.0, 1));
    plataformas.push_back(PlataformaTerreno(840.0, 320.0, 210.0, 18.0, 1));
    plataformas.push_back(PlataformaTerreno(1110.0, 350.0, 120.0, 18.0, 1));
    plataformas.push_back(PlataformaTerreno(1420.0, 300.0, 220.0, 18.0, 1));
    plataformas.push_back(PlataformaTerreno(1740.0, 280.0, 190.0, 18.0, 1));
    plataformas.push_back(PlataformaTerreno(2080.0, 320.0, 200.0, 18.0, 1));

    // 4 Gruas francesas abandonadas con cargas oscilantes (Fisica 2: Pendulo simple)
    double gravPendulo = (dificultad == DIFICULTAD_VETERANO) ? 680.0 : 460.0;
    ObstaculoPendulo* p1 = new ObstaculoPendulo(580.0, 90.0, 165.0, 0.72, 0.0);
    ObstaculoPendulo* p2 = new ObstaculoPendulo(950.0, 80.0, 195.0, 0.68, 1.5);
    ObstaculoPendulo* p3 = new ObstaculoPendulo(1530.0, 75.0, 180.0, 0.75, 3.1);
    ObstaculoPendulo* p4 = new ObstaculoPendulo(2160.0, 85.0, 190.0, 0.70, 0.8);
    p1->setGravedad(gravPendulo);
    p2->setGravedad(gravPendulo);
    p3->setGravedad(gravPendulo);
    p4->setGravedad(gravPendulo);
    pendulos.push_back(p1);
    pendulos.push_back(p2);
    pendulos.push_back(p3);
    pendulos.push_back(p4);

    // 5 Fragmentos del telegrama oficial de Bogota
    items.push_back(new ItemRecolectable(330.0, 290.0, ItemRecolectable::TIPO_TELEGRAMA));
    items.push_back(new ItemRecolectable(760.0, 395.0, ItemRecolectable::TIPO_TELEGRAMA));
    items.push_back(new ItemRecolectable(1155.0, 310.0, ItemRecolectable::TIPO_TELEGRAMA));
    items.push_back(new ItemRecolectable(1520.0, 260.0, ItemRecolectable::TIPO_TELEGRAMA));
    items.push_back(new ItemRecolectable(2180.0, 280.0, ItemRecolectable::TIPO_TELEGRAMA));

    // Potenciadores de las 2 caracteristicas de Sonic (Chili Dog = Impaciente, Blindaje = Acorazado)
    items.push_back(new ItemRecolectable(690.0, 395.0, ItemRecolectable::TIPO_CHILIDOG_VELOZ));
    items.push_back(new ItemRecolectable(1340.0, 395.0, ItemRecolectable::TIPO_BLINDAJE_PESADO));
    items.push_back(new ItemRecolectable(1960.0, 395.0, ItemRecolectable::TIPO_CHILIDOG_VELOZ));

    // Anillos dorados a lo largo de la ruta
    for (int i = 0; i < 12; i++) {
        items.push_back(new ItemRecolectable(180.0 + i * 185.0, 398.0, ItemRecolectable::TIPO_ANILLO));
    }
}

void MotorNivel::actualizar(double dt) {
    if (victoria || derrota) {
        return;
    }
    if (nivelActual == 1) {
        actualizarNivel1(dt);
    }
}

void MotorNivel::actualizarNivel1(double dt) {
    tiempoRestante -= dt;
    if (tiempoRestante <= 0.0) {
        tiempoRestante = 0.0;
        derrota = true;
        return;
    }

    double yAnterior = sonic->getY() + sonic->getAlto();
    sonic->actualizarFisica(dt);

    if (sonic->getX() < 0.0) {
        sonic->setPosicion(0.0, sonic->getY());
    }

    // Verificar aterrizaje y tipo de superficie (friccion)
    bool apoyado = false;
    double sx = sonic->getX() + sonic->getAncho() * 0.5;
    double syPie = sonic->getY() + sonic->getAlto();

    for (size_t i = 0; i < plataformas.size(); i++) {
        const PlataformaTerreno& pl = plataformas[i];
        if (sx >= pl.x && sx <= pl.x + pl.ancho) {
            if (sonic->getVy() >= 0.0 && yAnterior <= pl.y + 14.0 && syPie >= pl.y && syPie <= pl.y + pl.alto + 16.0) {
                sonic->aterrizarEn(pl.y);
                apoyado = true;
                if (pl.tipoTerreno == 2) {
                    sonic->setCoefFriccion(0.95); // Lodo del Darien
                } else if (pl.tipoTerreno == 1) {
                    sonic->setCoefFriccion(0.22); // Rieles metalicos
                } else {
                    sonic->setCoefFriccion(0.45); // Tierra firme
                }
                break;
            }
        }
    }
    if (!apoyado) {
        sonic->setEnSuelo(false);
    }

    // Si cae al abismo de excavacion
    if (sonic->getY() > 560.0) {
        sonic->recibirDano();
        if (sonic->getVidas() <= 0) {
            derrota = true;
            return;
        }
        sonic->reiniciarEstado(60.0, 360.0, false);
    }

    // Actualizar pendulos y colision con Sonic
    for (size_t i = 0; i < pendulos.size(); i++) {
        pendulos[i]->actualizarFisica(dt);
        if (sonic->colisionaCon(*pendulos[i])) {
            sonic->recibirDano();
            if (sonic->getVidas() <= 0) {
                derrota = true;
                return;
            }
        }
    }

    // Recoleccion de items
    for (size_t i = 0; i < items.size(); i++) {
        items[i]->actualizarFisica(dt);
        if (items[i]->estaActiva() && sonic->colisionaCon(*items[i])) {
            if (items[i]->getTipoItem() == ItemRecolectable::TIPO_TELEGRAMA) {
                fragmentosRecolectados++;
            }
            items[i]->aplicarEfecto(*sonic);
        }
    }

    // Meta en la locomotora final (x >= 2480) habiendo recogido los fragmentos
    if (sonic->getX() >= 2460.0 && fragmentosRecolectados >= fragmentosMeta) {
        victoria = true;
    }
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
