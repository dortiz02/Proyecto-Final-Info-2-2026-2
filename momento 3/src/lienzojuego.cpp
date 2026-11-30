#include "lienzojuego.h"
#include "excepcionjuego.h"
#include <QFileInfo>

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

    if (motor != nullptr && motor->getNivelActual() == 1) {
        dibujarNivel1(p);
    }
}

void LienzoJuego::dibujarNivel1(QPainter& p) {
    p.fillRect(rect(), QColor(125, 190, 232));

    PersonajeSonic* sonic = motor->getSonic();
    double camX = sonic->getX() - 220.0;
    if (camX < 0.0) camX = 0.0;
    if (camX > 1700.0) camX = 1700.0;

    p.save();
    p.translate(-camX, 0.0);

    // Plataformas y pantanos de lodo
    const std::vector<PlataformaTerreno>& plats = motor->getPlataformas();
    for (size_t i = 0; i < plats.size(); i++) {
        const PlataformaTerreno& pl = plats[i];
        if (pl.tipoTerreno == 2) {
            p.fillRect(QRectF(pl.x, pl.y, pl.ancho, pl.alto), QColor(74, 48, 22));
        } else if (pl.tipoTerreno == 1) {
            p.fillRect(QRectF(pl.x, pl.y, pl.ancho, pl.alto), QColor(85, 95, 110));
        } else {
            p.fillRect(QRectF(pl.x, pl.y, pl.ancho, pl.alto), QColor(115, 72, 36));
            p.fillRect(QRectF(pl.x, pl.y, pl.ancho, 8.0), QColor(42, 145, 48));
        }
    }

    // Dibujar Sonic
    if (cacheSprites.count("sonic_run.png")) {
        p.drawPixmap((int)sonic->getX(), (int)sonic->getY(), (int)sonic->getAncho(), (int)sonic->getAlto(), cacheSprites["sonic_run.png"]);
    } else {
        p.fillRect(QRectF(sonic->getX(), sonic->getY(), sonic->getAncho(), sonic->getAlto()), QColor(24, 116, 232));
    }

    p.restore();
}
