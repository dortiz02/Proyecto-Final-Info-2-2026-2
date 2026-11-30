#include "lienzojuego.h"
#include "excepcionjuego.h"
#include <QFileInfo>
#include <QFont>

LienzoJuego::LienzoJuego(MotorNivel* motorLogico, QWidget* parent)
    : QWidget(parent), motor(motorLogico), rutaAssets("assets/sprites/") {
    setMinimumSize(960, 540);
    cargarSprites();
}

LienzoJuego::~LienzoJuego() {
}

void LienzoJuego::cargarSprites() {
    const char* candidatos[5] = {
        "assets/sprites/",
        "../assets/sprites/",
        "../../assets/sprites/",
        "momento 3/assets/sprites/",
        "../momento 3/assets/sprites/"
    };
    for (int i = 0; i < 5; i++) {
        if (QFileInfo::exists(QString::fromUtf8(candidatos[i]) + "sonic_run.png")) {
            rutaAssets = candidatos[i];
            break;
        }
    }

    const char* nombres[9] = {
        "sonic_run.png", "sonic_spin.png", "arbol.png", "anillo.png",
        "telegrama.png", "chilidog.png", "blindaje.png", "torreta.png", "torre_telegrafo.png"
    };
    for (int i = 0; i < 9; i++) {
        QPixmap pix(QString::fromUtf8((rutaAssets + nombres[i]).c_str()));
        if (!pix.isNull()) {
            cacheSprites[nombres[i]] = pix;
        }
    }
}

void LienzoJuego::paintEvent(QPaintEvent* event) {
    (void)event;
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    if (motor == nullptr) return;

    if (motor->getNivelActual() == 1) {
        dibujarNivel1(p);
    } else {
        dibujarNivel2(p);
    }
    dibujarHUD(p);

    if (motor->esVictoria() || motor->esDerrota()) {
        p.fillRect(QRectF(210, 190, 540, 130), QColor(15, 23, 42, 230));
        p.setPen(QPen(motor->esVictoria() ? QColor(46, 213, 115) : QColor(235, 77, 75), 3));
        p.drawRect(QRectF(210, 190, 540, 130));

        p.setFont(QFont("Segoe UI", 16, QFont::Bold));
        p.setPen(Qt::white);
        QString titulo = motor->esVictoria()
                             ? (motor->getNivelActual() == 1 ? "¡NIVEL 1 COMPLETADO!" : "¡VICTORIA EN EL PUERTO DE COLON!")
                             : "¡MISION FALLIDA!";
        QString sub = motor->esVictoria()
                          ? (motor->getNivelActual() == 1 ? "Presiona la tecla '2' para avanzar al Nivel 2" : "Has defendido las comunicaciones del Istmo (Tecla R para reiniciar)")
                          : "Presiona la tecla 'R' para reintentar el nivel";
        p.drawText(QRectF(220, 208, 520, 40), Qt::AlignCenter, titulo);
        p.setFont(QFont("Segoe UI", 11));
        p.drawText(QRectF(220, 255, 520, 40), Qt::AlignCenter, sub);
    }
}

void LienzoJuego::dibujarNivel1(QPainter& p) {
    p.fillRect(rect(), QColor(135, 196, 235));
    p.fillRect(QRectF(0, 340, width(), 120), QColor(82, 138, 88));

    PersonajeSonic* sonic = motor->getSonic();
    double camX = sonic->getX() - 240.0;
    if (camX < 0.0) camX = 0.0;
    if (camX > 1700.0) camX = 1700.0;

    p.save();
    p.translate(-camX, 0.0);

    for (int ax = 40; ax < 2500; ax += 160) {
        if (cacheSprites.count("arbol.png")) {
            p.drawPixmap(ax, 382, 56, 58, cacheSprites["arbol.png"]);
        }
    }

    const std::vector<PlataformaTerreno>& plats = motor->getPlataformas();
    for (size_t i = 0; i < plats.size(); i++) {
        const PlataformaTerreno& pl = plats[i];
        if (pl.tipoTerreno == 2) {
            p.fillRect(QRectF(pl.x, pl.y, pl.ancho, pl.alto), QColor(72, 46, 20));
            p.setPen(QColor(220, 180, 120));
            p.drawText(QRectF(pl.x, pl.y + 8, pl.ancho, 20), Qt::AlignCenter, "LODO DARIEN");
        } else if (pl.tipoTerreno == 1) {
            p.fillRect(QRectF(pl.x, pl.y, pl.ancho, pl.alto), QColor(75, 85, 98));
            p.setPen(QPen(QColor(180, 190, 205), 2));
            p.drawLine((int)pl.x, (int)pl.y + 4, (int)(pl.x + pl.ancho), (int)pl.y + 4);
        } else {
            p.fillRect(QRectF(pl.x, pl.y, pl.ancho, pl.alto), QColor(120, 74, 34));
            p.fillRect(QRectF(pl.x, pl.y, pl.ancho, 8.0), QColor(38, 142, 44));
        }
    }

    p.fillRect(QRectF(2480, 355, 110, 85), QColor(45, 52, 64));
    p.fillRect(QRectF(2495, 325, 24, 30), QColor(25, 30, 38));
    p.setPen(Qt::white);
    p.drawText(QRectF(2480, 385, 110, 25), Qt::AlignCenter, "TREN A COLON");

    const std::vector<ObstaculoPendulo*>& pends = motor->getPendulos();
    for (size_t i = 0; i < pends.size(); i++) {
        ObstaculoPendulo* pd = pends[i];
        p.fillRect(QRectF(pd->getPivoteX() - 35, pd->getPivoteY() - 10, 70, 12), QColor(60, 68, 80));
        p.setPen(QPen(QColor(95, 60, 25), 3));
        p.drawLine((int)pd->getPivoteX(), (int)pd->getPivoteY(),
                   (int)(pd->getX() + pd->getAncho() * 0.5), (int)(pd->getY() + pd->getAlto() * 0.5));
        p.setBrush(QColor(130, 140, 155));
        p.setPen(QPen(QColor(40, 46, 56), 2));
        p.drawRect(QRectF(pd->getX(), pd->getY(), pd->getAncho(), pd->getAlto()));
    }

    const std::vector<ItemRecolectable*>& items = motor->getItems();
    for (size_t i = 0; i < items.size(); i++) {
        ItemRecolectable* it = items[i];
        if (!it->estaActiva()) continue;
        std::string sp = "anillo.png";
        if (it->getTipoItem() == ItemRecolectable::TIPO_TELEGRAMA) sp = "telegrama.png";
        else if (it->getTipoItem() == ItemRecolectable::TIPO_CHILIDOG_VELOZ) sp = "chilidog.png";
        else if (it->getTipoItem() == ItemRecolectable::TIPO_BLINDAJE_PESADO) sp = "blindaje.png";

        if (cacheSprites.count(sp)) {
            p.drawPixmap((int)it->getX(), (int)it->getY(), (int)it->getAncho(), (int)it->getAlto(), cacheSprites[sp]);
        } else {
            p.fillRect(QRectF(it->getX(), it->getY(), it->getAncho(), it->getAlto()), Qt::yellow);
        }
    }

    if (sonic->esHiperVeloz()) {
        p.setBrush(QColor(255, 165, 0, 110));
        p.setPen(Qt::NoPen);
        p.drawEllipse(QRectF(sonic->getX() - 8, sonic->getY() - 8, sonic->getAncho() + 16, sonic->getAlto() + 16));
    } else if (sonic->esAcorazado()) {
        p.setBrush(QColor(180, 210, 240, 130));
        p.setPen(QPen(QColor(56, 189, 248), 2));
        p.drawEllipse(QRectF(sonic->getX() - 8, sonic->getY() - 8, sonic->getAncho() + 16, sonic->getAlto() + 16));
    }

    if (cacheSprites.count("sonic_run.png")) {
        p.drawPixmap((int)sonic->getX(), (int)sonic->getY(), (int)sonic->getAncho(), (int)sonic->getAlto(), cacheSprites["sonic_run.png"]);
    } else {
        p.fillRect(QRectF(sonic->getX(), sonic->getY(), sonic->getAncho(), sonic->getAlto()), QColor(24, 116, 232));
    }

    p.restore();
}

void LienzoJuego::dibujarNivel2(QPainter& p) {
    p.fillRect(rect(), QColor(24, 102, 156));

    p.setBrush(QColor(68, 76, 90));
    p.setPen(QPen(QColor(35, 40, 50), 3));
    p.drawRoundedRect(QRectF(180, 48, 600, 88), 18, 18);
    p.setPen(Qt::white);
    p.drawText(QRectF(195, 54, 210, 22), "ACORAZADO USS NASHVILLE");

    p.setBrush(QColor(186, 146, 96));
    p.setPen(QPen(QColor(82, 50, 20), 6));
    p.drawRect(QRectF(110, 150, 740, 335));

    const std::vector<PlataformaTerreno>& plats = motor->getPlataformas();
    for (size_t i = 0; i < plats.size(); i++) {
        const PlataformaTerreno& b = plats[i];
        p.fillRect(QRectF(b.x, b.y, b.ancho, b.alto), QColor(70, 80, 95));
        p.setPen(QPen(QColor(56, 189, 248), 2));
        p.drawRect(QRectF(b.x, b.y, b.ancho, b.alto));
    }

    const std::vector<TorreTelegrafo*>& torres = motor->getTorres();
    for (size_t i = 0; i < torres.size(); i++) {
        TorreTelegrafo* t = torres[i];
        if (t->estaActivada()) {
            p.setBrush(QColor(46, 213, 115, 130));
            p.setPen(QPen(QColor(46, 213, 115), 2));
            p.drawEllipse(QRectF(t->getX() - 8, t->getY() - 8, t->getAncho() + 16, t->getAlto() + 16));
        }
        if (cacheSprites.count("torre_telegrafo.png")) {
            p.drawPixmap((int)t->getX(), (int)t->getY(), (int)t->getAncho(), (int)t->getAlto(), cacheSprites["torre_telegrafo.png"]);
        }
    }

    const std::vector<ItemRecolectable*>& items = motor->getItems();
    for (size_t i = 0; i < items.size(); i++) {
        ItemRecolectable* it = items[i];
        if (!it->estaActiva()) continue;
        std::string sp = "anillo.png";
        if (it->getTipoItem() == ItemRecolectable::TIPO_CHILIDOG_VELOZ) sp = "chilidog.png";
        else if (it->getTipoItem() == ItemRecolectable::TIPO_BLINDAJE_PESADO) sp = "blindaje.png";
        if (cacheSprites.count(sp)) {
            p.drawPixmap((int)it->getX(), (int)it->getY(), (int)it->getAncho(), (int)it->getAlto(), cacheSprites[sp]);
        }
    }

    AgenteArtillero* ag = motor->getAgenteNaval();
    if (ag != nullptr) {
        if (cacheSprites.count("torreta.png")) {
            p.drawPixmap((int)ag->getX(), (int)ag->getY(), (int)ag->getAncho(), (int)ag->getAlto(), cacheSprites["torreta.png"]);
        } else {
            p.fillRect(QRectF(ag->getX(), ag->getY(), ag->getAncho(), ag->getAlto()), Qt::darkGray);
        }
        p.setPen(QPen(QColor(235, 64, 52, 160), 1, Qt::DashLine));
        p.drawEllipse(QPointF(ag->getObjetivoPredichoX(), ag->getObjetivoPredichoY()), 18, 18);
    }

    const std::vector<ProyectilMortero*>& proys = motor->getProyectiles();
    for (size_t i = 0; i < proys.size(); i++) {
        ProyectilMortero* pr = proys[i];
        if (!pr->estaActiva()) continue;
        double cx = pr->getX() + pr->getAncho() * 0.5;
        double cy = pr->getY() + pr->getAlto() * 0.5;
        double rSombra = pr->calcularRadioSombra();

        p.setBrush(QColor(20, 20, 20, 125));
        p.setPen(QPen(QColor(220, 40, 40, 180), 2));
        p.drawEllipse(QPointF(cx, cy), rSombra, rSombra);

        if (!pr->verificarImpactoEnMuelle()) {
            p.setBrush(QColor(30, 35, 42));
            p.setPen(QPen(QColor(245, 140, 30), 2));
            p.drawEllipse(QPointF(cx, cy - pr->getAlturaZ() * 0.35), 9, 9);
        } else {
            p.setBrush(QColor(255, 120, 20, 200));
            p.drawEllipse(QPointF(cx, cy), pr->getRadioImpacto(), pr->getRadioImpacto());
        }
    }

    PersonajeSonic* sonic = motor->getSonic();
    std::string spSonic = sonic->estaEnSpinDash() ? "sonic_spin.png" : "sonic_run.png";
    if (cacheSprites.count(spSonic)) {
        p.drawPixmap((int)sonic->getX(), (int)sonic->getY(), (int)sonic->getAncho(), (int)sonic->getAlto(), cacheSprites[spSonic]);
    }

    if (motor->hayRafagaViento()) {
        p.setPen(QPen(QColor(180, 235, 255, 190), 2, Qt::DashLine));
        for (int wy = 180; wy <= 450; wy += 45) {
            p.drawLine(140, wy, 820, wy);
        }
    }
}

void LienzoJuego::dibujarHUD(QPainter& p) {
    p.fillRect(QRectF(0, 0, width(), 42), QColor(15, 23, 42, 225));
    p.setPen(Qt::white);
    QFont f("Segoe UI", 10, QFont::Bold);
    p.setFont(f);

    PersonajeSonic* s = motor->getSonic();
    QString info = QString("Nivel %1 | Vidas: %2 | Anillos: %3 | Tiempo: %4 s")
                       .arg(motor->getNivelActual())
                       .arg(s->getVidas())
                       .arg(s->getAnillos())
                       .arg((int)motor->getTiempoRestante());

    if (motor->getNivelActual() == 1) {
        info += QString(" | Telegramas: %1/%2").arg(motor->getFragmentosRecolectados()).arg(motor->getFragmentosMeta());
    } else if (motor->getAgenteNaval() != nullptr) {
        info += QString(" | Torres: %1/3 | Blindaje Barco: %2/5 | IA Dir Pref: %3")
                    .arg(motor->getTorresActivadas())
                    .arg(motor->getAgenteNaval()->getResistenciaBlindaje())
                    .arg(motor->getAgenteNaval()->obtenerDireccionMasProbable());
    }

    if (s->esHiperVeloz()) {
        info += QString(" | [IMPACIENTE HIPER-VELOZ: %1s]").arg((int)s->getTiempoEstadoRestante());
    } else if (s->esAcorazado()) {
        info += QString(" | [ACORAZADO PESADO: %1s]").arg((int)s->getTiempoEstadoRestante());
    }
    if (motor->hayRafagaViento()) {
        info += " | [VIENTO COSTERO ACTIVO]";
    }

    p.drawText(QRectF(14, 6, width() - 28, 30), Qt::AlignVCenter | Qt::AlignLeft, info);
}
