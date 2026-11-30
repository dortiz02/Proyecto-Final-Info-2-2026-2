#include "motornivel.h"
#include <cmath>

MotorNivel::MotorNivel()
    : nivelActual(1), dificultad(DIFICULTAD_CADETE),
      tiempoRestante(90.0), fragmentosRecolectados(0), fragmentosMeta(5),
      victoria(false), derrota(false),
      relojDisparoAgente(0.0), relojCicloViento(0.0), rafagaVientoActiva(false),
      fuerzaVientoX(0.0), fuerzaVientoY(0.0),
      ultimoDisparoSonicX(480.0), ultimoDisparoSonicY(340.0),
      evSalto(false), evItem(false), evExplosion(false),
      sonic(nullptr), agenteNaval(nullptr) {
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
    relojDisparoAgente = 0.0;
    relojCicloViento = 0.0;
    rafagaVientoActiva = false;
    fuerzaVientoX = 0.0;
    fuerzaVientoY = 0.0;
    sonic->setVidas(3);

    if (nivelActual == 1) {
        construirNivel1();
    } else {
        construirNivel2();
    }
}

void MotorNivel::construirNivel1() {
    tiempoRestante = 90.0;
    fragmentosMeta = 5;
    sonic->reiniciarEstado(60.0, 370.0, false);

    plataformas.push_back(PlataformaTerreno(0.0, 440.0, 460.0, 80.0, 0));
    plataformas.push_back(PlataformaTerreno(460.0, 448.0, 200.0, 72.0, 2));
    plataformas.push_back(PlataformaTerreno(660.0, 440.0, 440.0, 80.0, 0));
    plataformas.push_back(PlataformaTerreno(1240.0, 440.0, 460.0, 80.0, 0));
    plataformas.push_back(PlataformaTerreno(1700.0, 448.0, 220.0, 72.0, 2));
    plataformas.push_back(PlataformaTerreno(1920.0, 440.0, 750.0, 80.0, 0));

    plataformas.push_back(PlataformaTerreno(260.0, 330.0, 170.0, 18.0, 1));
    plataformas.push_back(PlataformaTerreno(500.0, 270.0, 180.0, 18.0, 1));
    plataformas.push_back(PlataformaTerreno(840.0, 320.0, 210.0, 18.0, 1));
    plataformas.push_back(PlataformaTerreno(1110.0, 350.0, 120.0, 18.0, 1));
    plataformas.push_back(PlataformaTerreno(1420.0, 300.0, 220.0, 18.0, 1));
    plataformas.push_back(PlataformaTerreno(1740.0, 280.0, 190.0, 18.0, 1));
    plataformas.push_back(PlataformaTerreno(2080.0, 320.0, 200.0, 18.0, 1));

    double gravPendulo = (dificultad == DIFICULTAD_VETERANO) ? 720.0 : 450.0;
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

    items.push_back(new ItemRecolectable(330.0, 290.0, ItemRecolectable::TIPO_TELEGRAMA));
    items.push_back(new ItemRecolectable(760.0, 395.0, ItemRecolectable::TIPO_TELEGRAMA));
    items.push_back(new ItemRecolectable(1155.0, 310.0, ItemRecolectable::TIPO_TELEGRAMA));
    items.push_back(new ItemRecolectable(1520.0, 260.0, ItemRecolectable::TIPO_TELEGRAMA));
    items.push_back(new ItemRecolectable(2180.0, 280.0, ItemRecolectable::TIPO_TELEGRAMA));

    items.push_back(new ItemRecolectable(690.0, 395.0, ItemRecolectable::TIPO_CHILIDOG_VELOZ));
    items.push_back(new ItemRecolectable(1340.0, 395.0, ItemRecolectable::TIPO_BLINDAJE_PESADO));
    items.push_back(new ItemRecolectable(1960.0, 395.0, ItemRecolectable::TIPO_CHILIDOG_VELOZ));

    for (int i = 0; i < 12; i++) {
        items.push_back(new ItemRecolectable(180.0 + i * 185.0, 398.0, ItemRecolectable::TIPO_ANILLO));
    }
}

void MotorNivel::construirNivel2() {
    tiempoRestante = 110.0;
    fragmentosMeta = 3;
    sonic->reiniciarEstado(460.0, 380.0, true);

    // Abstraccion de dificultad NO trivial: cambia la ventana cognitiva del Agente Inteligente
    int ventanaIA = (dificultad == DIFICULTAD_VETERANO) ? 8 : 3;
    agenteNaval = new AgenteArtillero(442.0, 74.0, ventanaIA);

    // 3 Torres telegraficas en el muelle de Colon
    torres.push_back(new TorreTelegrafo(1, 180.0, 220.0));
    torres.push_back(new TorreTelegrafo(2, 458.0, 425.0));
    torres.push_back(new TorreTelegrafo(3, 735.0, 220.0));

    // Barricadas reflectoras dentro del muelle para rebotar con Spin Dash (Fisica 3)
    plataformas.push_back(PlataformaTerreno(260.0, 295.0, 110.0, 22.0, 3));
    plataformas.push_back(PlataformaTerreno(590.0, 295.0, 110.0, 22.0, 3));

    // Potenciadores en el muelle
    items.push_back(new ItemRecolectable(320.0, 210.0, ItemRecolectable::TIPO_CHILIDOG_VELOZ));
    items.push_back(new ItemRecolectable(620.0, 210.0, ItemRecolectable::TIPO_BLINDAJE_PESADO));
    items.push_back(new ItemRecolectable(230.0, 410.0, ItemRecolectable::TIPO_ANILLO));
    items.push_back(new ItemRecolectable(710.0, 410.0, ItemRecolectable::TIPO_ANILLO));
}

void MotorNivel::actualizar(double dt) {
    if (victoria || derrota) {
        return;
    }
    if (nivelActual == 1) {
        actualizarNivel1(dt);
    } else {
        actualizarNivel2(dt);
    }
}

void MotorNivel::actualizarNivel1(double dt) {
    tiempoRestante -= dt;
    if (tiempoRestante <= 0.0) {
        tiempoRestante = 0.0;
        derrota = true;
        return;
    }

    // En dificultad Veterano del Istmo tambien hay perturbacion de viento cruzado en Nivel 1
    if (dificultad == DIFICULTAD_VETERANO) {
        relojCicloViento += dt;
        fuerzaVientoX = -95.0 * std::sin(relojCicloViento * 1.2);
        rafagaVientoActiva = std::abs(fuerzaVientoX) > 45.0;
        if (!sonic->estaEnSuelo()) {
            sonic->aplicarFuerzaViento(fuerzaVientoX, 0.0, 0.15, dt);
        }
    }

    double yAnterior = sonic->getY() + sonic->getAlto();
    sonic->actualizarFisica(dt);

    if (sonic->getX() < 0.0) {
        sonic->setPosicion(0.0, sonic->getY());
    }

    bool apoyado = false;
    double sx = sonic->getX() + sonic->getAncho() * 0.5;
    double syPie = sonic->getY() + sonic->getAlto();

    for (size_t i = 0; i < plataformas.size(); i++) {
        const PlataformaTerreno& pl = plataformas[i];
        if (sx >= pl.x && sx <= pl.x + pl.ancho) {
            if (sonic->getVy() >= 0.0 && yAnterior <= pl.y + 14.0 && syPie >= pl.y && syPie <= pl.y + pl.alto + 16.0) {
                sonic->aterrizarEn(pl.y);
                apoyado = true;
                if (pl.tipoTerreno == 2) sonic->setCoefFriccion(0.95);
                else if (pl.tipoTerreno == 1) sonic->setCoefFriccion(0.22);
                else sonic->setCoefFriccion(0.45);
                break;
            }
        }
    }
    if (!apoyado) {
        sonic->setEnSuelo(false);
    }

    if (sonic->getY() > 560.0) {
        sonic->recibirDano();
        evExplosion = true;
        if (sonic->getVidas() <= 0) {
            derrota = true;
            return;
        }
        sonic->reiniciarEstado(60.0, 360.0, false);
    }

    for (size_t i = 0; i < pendulos.size(); i++) {
        pendulos[i]->actualizarFisica(dt);
        if (sonic->colisionaCon(*pendulos[i])) {
            if (sonic->recibirDano()) {
                evExplosion = true;
            }
            if (sonic->getVidas() <= 0) {
                derrota = true;
                return;
            }
        }
    }

    for (size_t i = 0; i < items.size(); i++) {
        items[i]->actualizarFisica(dt);
        if (items[i]->estaActiva() && sonic->colisionaCon(*items[i])) {
            if (items[i]->getTipoItem() == ItemRecolectable::TIPO_TELEGRAMA) {
                fragmentosRecolectados++;
            }
            items[i]->aplicarEfecto(*sonic);
            evItem = true;
        }
    }

    if (sonic->getX() >= 2460.0 && fragmentosRecolectados >= fragmentosMeta) {
        victoria = true;
    }
}

void MotorNivel::actualizarNivel2(double dt) {
    tiempoRestante -= dt;
    if (tiempoRestante <= 0.0) {
        tiempoRestante = 0.0;
        derrota = true;
        return;
    }

    // Evento temporal de rafagas de viento del Caribe (Fisica 3)
    relojCicloViento += dt;
    double periodoViento = (dificultad == DIFICULTAD_VETERANO) ? 8.0 : 12.0;
    if (std::fmod(relojCicloViento, periodoViento) >= periodoViento - 3.5) {
        rafagaVientoActiva = true;
        fuerzaVientoX = (dificultad == DIFICULTAD_VETERANO) ? 260.0 : 165.0;
        fuerzaVientoY = 45.0 * std::sin(relojCicloViento * 2.0);
        sonic->aplicarFuerzaViento(fuerzaVientoX, fuerzaVientoY, 0.35, dt);
    } else {
        rafagaVientoActiva = false;
        fuerzaVientoX = 0.0;
        fuerzaVientoY = 0.0;
    }

    sonic->actualizarFisica(dt);

    // Rebotes con los 4 bordes del muelle de Colon (Fisica 3: restitucion e)
    if (sonic->getX() < 110.0) {
        sonic->setPosicion(110.0, sonic->getY());
        sonic->resolverReboteMuro(1.0, 0.0);
    } else if (sonic->getX() + sonic->getAncho() > 850.0) {
        sonic->setPosicion(850.0 - sonic->getAncho(), sonic->getY());
        sonic->resolverReboteMuro(-1.0, 0.0);
    }
    if (sonic->getY() < 150.0) {
        sonic->setPosicion(sonic->getX(), 150.0);
        sonic->resolverReboteMuro(0.0, 1.0);
    } else if (sonic->getY() + sonic->getAlto() > 485.0) {
        sonic->setPosicion(sonic->getX(), 485.0 - sonic->getAlto());
        sonic->resolverReboteMuro(0.0, -1.0);
    }

    // Rebote con las barricadas interiores del muelle
    for (size_t i = 0; i < plataformas.size(); i++) {
        const PlataformaTerreno& b = plataformas[i];
        bool colX = (sonic->getX() < b.x + b.ancho) && (sonic->getX() + sonic->getAncho() > b.x);
        bool colY = (sonic->getY() < b.y + b.alto) && (sonic->getY() + sonic->getAlto() > b.y);
        if (colX && colY) {
            if (sonic->getVy() > 0.0) {
                sonic->setPosicion(sonic->getX(), b.y - sonic->getAlto());
                sonic->resolverReboteMuro(0.0, -1.0);
            } else {
                sonic->setPosicion(sonic->getX(), b.y + b.alto);
                sonic->resolverReboteMuro(0.0, 1.0);
            }
        }
    }

    // Interaccion con las 3 torres telegraficas
    for (size_t i = 0; i < torres.size(); i++) {
        torres[i]->actualizarFisica(dt);
        if (sonic->colisionaCon(*torres[i])) {
            if (torres[i]->recibirImpactoSpinDash(sonic->estaEnSpinDash())) {
                evItem = true;
            }
            sonic->resolverReboteMuro(0.0, 1.0);
        }
    }

    // Recoleccion de items en el muelle
    for (size_t i = 0; i < items.size(); i++) {
        items[i]->actualizarFisica(dt);
        if (items[i]->estaActiva() && sonic->colisionaCon(*items[i])) {
            items[i]->aplicarEfecto(*sonic);
            evItem = true;
        }
    }

    // Ciclo del Agente Inteligente (Percepcion -> Razonamiento -> Accion -> Aprendizaje)
    if (agenteNaval != nullptr) {
        agenteNaval->actualizarFisica(dt);

        // Si Sonic golpea la torreta naval estando en Spin Dash
        if (sonic->estaEnSpinDash() && sonic->getY() <= 165.0 &&
            sonic->getX() + sonic->getAncho() >= agenteNaval->getX() - 15.0 &&
            sonic->getX() <= agenteNaval->getX() + agenteNaval->getAncho() + 15.0) {
            if (agenteNaval->recibirImpactoSonic()) {
                evExplosion = true;
            }
            sonic->resolverReboteMuro(0.0, 1.0);
        }

        relojDisparoAgente += dt;
        double cadencia = (dificultad == DIFICULTAD_VETERANO) ? 2.1 : 3.0;
        if (relojDisparoAgente >= cadencia) {
            relojDisparoAgente = 0.0;
            double tVuelo = (dificultad == DIFICULTAD_VETERANO) ? 1.15 : 1.45;
            agenteNaval->percibir(*sonic);
            agenteNaval->razonar(tVuelo);
            ultimoDisparoSonicX = sonic->getX();
            ultimoDisparoSonicY = sonic->getY();
            proyectiles.push_back(agenteNaval->actuar(tVuelo));
        }
    }

    // Actualizar proyectiles de mortero y ejecutar Etapa 4 (Aprendizaje) al impactar
    for (size_t i = 0; i < proyectiles.size(); i++) {
        ProyectilMortero* pr = proyectiles[i];
        if (!pr->estaActiva()) continue;
        bool habiaImpactado = pr->verificarImpactoEnMuelle();
        pr->actualizarFisica(dt);
        if (!habiaImpactado && pr->verificarImpactoEnMuelle()) {
            evExplosion = true;
            // El agente aprende hacia que direccion real esquivo Sonic durante el vuelo del obus
            if (agenteNaval != nullptr) {
                agenteNaval->aprender(clasificarManiobraEsquive());
            }
            double cx = sonic->getX() + sonic->getAncho() * 0.5;
            double cy = sonic->getY() + sonic->getAlto() * 0.5;
            if (pr->afectaPunto(cx, cy)) {
                sonic->recibirDano();
                if (sonic->getVidas() <= 0) {
                    derrota = true;
                    return;
                }
            }
        }
    }

    // Condicion de victoria del Nivel 2: 3 torres activadas y blindaje de torreta naval en 0
    if (getTorresActivadas() >= 3 && agenteNaval != nullptr && agenteNaval->getResistenciaBlindaje() <= 0) {
        victoria = true;
    }
}

int MotorNivel::clasificarManiobraEsquive() const {
    double dx = sonic->getX() - ultimoDisparoSonicX;
    double dy = sonic->getY() - ultimoDisparoSonicY;
    if (std::abs(dx) < 18.0 && std::abs(dy) < 18.0) {
        return AgenteArtillero::DIR_QUIETO;
    }
    if (std::abs(dx) >= std::abs(dy)) {
        return (dx > 0.0) ? AgenteArtillero::DIR_ESTE : AgenteArtillero::DIR_OESTE;
    }
    return (dy > 0.0) ? AgenteArtillero::DIR_SUR : AgenteArtillero::DIR_NORTE;
}

bool MotorNivel::consumirEventoSalto() { bool r = evSalto; evSalto = false; return r; }
bool MotorNivel::consumirEventoItem() { bool r = evItem; evItem = false; return r; }
bool MotorNivel::consumirEventoExplosion() { bool r = evExplosion; evExplosion = false; return r; }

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
int MotorNivel::getTorresActivadas() const {
    int c = 0;
    for (size_t i = 0; i < torres.size(); i++) {
        if (torres[i]->estaActivada()) c++;
    }
    return c;
}
bool MotorNivel::hayRafagaViento() const { return rafagaVientoActiva; }
double MotorNivel::getFuerzaVientoX() const { return fuerzaVientoX; }
bool MotorNivel::esVictoria() const { return victoria; }
bool MotorNivel::esDerrota() const { return derrota; }
