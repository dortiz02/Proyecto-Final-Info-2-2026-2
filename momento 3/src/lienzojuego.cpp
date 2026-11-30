#include "lienzojuego.h"
#include "excepcionjuego.h"
#include <QFileInfo>
#include <QCoreApplication>
#include <QTransform>
#include <QLinearGradient>
#include <QRadialGradient>
#include <QPolygonF>
#include <QFont>
#include <cmath>

LienzoJuego::LienzoJuego(MotorNivel* motorLogico, QWidget* parent)
    : QWidget(parent), motor(motorLogico), rutaAssets("assets/sprites/"), contadorAnimacion(0) {
    setMinimumSize(960, 540);
    cargarSprites();
}

LienzoJuego::~LienzoJuego() {
}

void LienzoJuego::cargarSprites() {
    QString appDir = QCoreApplication::applicationDirPath();
    const int CANT_RUTAS = 12;
    QString candidatos[CANT_RUTAS] = {
        "assets/sprites/",
        "../assets/sprites/",
        "../../assets/sprites/",
        "../../../assets/sprites/",
        "../../../../assets/sprites/",
        "momento 3/assets/sprites/",
        "../momento 3/assets/sprites/",
        appDir + "/assets/sprites/",
        appDir + "/../assets/sprites/",
        appDir + "/../../assets/sprites/",
        appDir + "/../../../assets/sprites/",
        appDir + "/../../../../assets/sprites/"
    };

    for (int i = 0; i < CANT_RUTAS; i++) {
        if (QFileInfo::exists(candidatos[i] + "sonic_run1.png") ||
            QFileInfo::exists(candidatos[i] + "sonic_run.png")) {
            rutaAssets = candidatos[i].toStdString();
            break;
        }
    }

    const char* nombres[19] = {
        "sonic_idle.png", "sonic_run.png", "sonic_run1.png", "sonic_run2.png",
        "sonic_run3.png", "sonic_run4.png", "sonic_spin.png", "sonic_spin1.png",
        "sonic_spin2.png", "sonic_spin3.png", "arbol.png", "anillo.png",
        "telegrama.png", "chilidog.png", "blindaje.png", "torreta.png",
        "torre_telegrafo.png", "torre_activa.png", "locomotora.png"
    };
    for (int i = 0; i < 19; i++) {
        QPixmap pix(QString::fromUtf8((rutaAssets + nombres[i]).c_str()));
        if (!pix.isNull()) {
            cacheSprites[nombres[i]] = pix;
        }
    }
}

QPixmap LienzoJuego::obtenerSpriteSonic(const PersonajeSonic* sonic) {
    std::string clave = "sonic_idle.png";
    double rapidez = std::sqrt(sonic->getVx() * sonic->getVx() + sonic->getVy() * sonic->getVy());

    if (!sonic->esVistaCenital() && !sonic->estaEnSuelo()) {
        // Cuando salta en el Nivel 1 se hace bolita giratoria en el aire
        int frameSpin = (contadorAnimacion / 3) % 3 + 1;
        clave = "sonic_spin" + std::to_string(frameSpin) + ".png";
    } else if (sonic->estaEnSpinDash()) {
        // En Spin Dash en el Nivel 2 rota rapidamente entre los 3 frames de giro
        int frameSpin = (contadorAnimacion / 2) % 3 + 1;
        clave = "sonic_spin" + std::to_string(frameSpin) + ".png";
    } else if (rapidez > 8.0) {
        // Animacion de 4 cuadros corriendo (mas rapida si va en modo Impaciente/Hiper-Veloz)
        int divisor = sonic->esHiperVeloz() ? 2 : 4;
        int frameRun = (contadorAnimacion / divisor) % 4 + 1;
        clave = "sonic_run" + std::to_string(frameRun) + ".png";
    } else {
        clave = "sonic_idle.png";
    }

    if (!cacheSprites.count(clave)) {
        clave = sonic->estaEnSpinDash() ? "sonic_spin.png" : "sonic_run.png";
    }
    QPixmap sprite = cacheSprites[clave];

    // Si Sonic se mueve o mira hacia la izquierda (hacia atras), volteamos horizontalmente el sprite
    if (!sonic->estaMirandoDerecha() && !sprite.isNull()) {
        return sprite.transformed(QTransform().scale(-1.0, 1.0));
    }
    return sprite;
}

void LienzoJuego::paintEvent(QPaintEvent* event) {
    (void)event;
    contadorAnimacion++;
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
        p.fillRect(QRectF(210, 190, 540, 130), QColor(15, 23, 42, 235));
        p.setPen(QPen(motor->esVictoria() ? QColor(46, 213, 115) : QColor(235, 77, 75), 3));
        p.drawRoundedRect(QRectF(210, 190, 540, 130), 10, 10);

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
    // 1. Cielo tropical con degradado y sol del Darien
    QLinearGradient cielo(0, 0, 0, 440);
    cielo.setColorAt(0.0, QColor(72, 158, 224));
    cielo.setColorAt(0.65, QColor(162, 216, 245));
    cielo.setColorAt(1.0, QColor(218, 240, 225));
    p.fillRect(rect(), cielo);

    // Sol y nubes con parallax suave
    PersonajeSonic* sonic = motor->getSonic();
    double camX = sonic->getX() - 240.0;
    if (camX < 0.0) camX = 0.0;
    if (camX > 1700.0) camX = 1700.0;

    p.setPen(Qt::NoPen);
    p.setBrush(QColor(255, 244, 180, 200));
    p.drawEllipse(QPointF(780 - camX * 0.05, 95), 42, 42);

    p.setBrush(QColor(255, 255, 255, 190));
    for (int i = 0; i < 6; i++) {
        double nx = std::fmod(i * 240.0 - camX * 0.18 + 2000.0, 1200.0) - 100.0;
        double ny = 75.0 + (i % 3) * 28.0;
        p.drawRoundedRect(QRectF(nx, ny, 95, 26), 13, 13);
        p.drawEllipse(QRectF(nx + 18, ny - 12, 42, 28));
    }

    // 2. Cordilleras del Darien y excavacion del Corte de Culebra en segundo plano (parallax)
    p.setBrush(QColor(58, 108, 74));
    QPolygonF montanasLejanas;
    montanasLejanas << QPointF(0, 450) << QPointF(0, 270)
                    << QPointF(180 - std::fmod(camX * 0.25, 400.0), 195)
                    << QPointF(390 - std::fmod(camX * 0.25, 400.0), 260)
                    << QPointF(620 - std::fmod(camX * 0.25, 400.0), 180)
                    << QPointF(850 - std::fmod(camX * 0.25, 400.0), 255)
                    << QPointF(1050, 210) << QPointF(1050, 450);
    p.drawPolygon(montanasLejanas);

    // Colinas intermedias de selva
    p.setBrush(QColor(44, 124, 62));
    for (int hx = -100; hx < 1100; hx += 220) {
        double dx = hx - std::fmod(camX * 0.45, 220.0);
        p.drawEllipse(QRectF(dx, 325, 280, 160));
    }

    // Agua turbia al fondo de los abismos de excavacion
    p.fillRect(QRectF(0, 468, width(), 80), QColor(36, 82, 92));

    p.save();
    p.translate(-camX, 0.0);

    // Postes de telegrafo de 1903 y cables a lo largo de la ruta
    p.setPen(QPen(QColor(55, 42, 28), 3));
    for (int px = 120; px < 2450; px += 340) {
        p.fillRect(QRectF(px, 310, 8, 135), QColor(92, 58, 28));
        p.fillRect(QRectF(px - 14, 320, 36, 5), QColor(72, 44, 20));
        if (px + 340 < 2450) {
            p.setPen(QPen(QColor(40, 45, 52, 160), 1));
            p.drawLine(px + 4, 322, px + 344, 322);
        }
    }

    // Arboles detallados de la selva del Darien
    for (int ax = 35; ax < 2440; ax += 155) {
        if ((ax > 430 && ax < 650) || (ax > 1060 && ax < 1260) || (ax > 1670 && ax < 1920)) {
            continue;
        }
        if (cacheSprites.count("arbol.png")) {
            p.drawPixmap(ax, 344, 84, 98, cacheSprites["arbol.png"]);
        }
    }

    // 3. Plataformas: tierra con capas de roca, pantanos con burbujas (sin texto "LODO") y rieles con durmientes
    const std::vector<PlataformaTerreno>& plats = motor->getPlataformas();
    for (size_t i = 0; i < plats.size(); i++) {
        const PlataformaTerreno& pl = plats[i];
        if (pl.tipoTerreno == 2) {
            // Pantano de lodo texturizado con burbujas y juncos (sin texto)
            QLinearGradient gradLodo(0, pl.y, 0, pl.y + pl.alto);
            gradLodo.setColorAt(0.0, QColor(92, 60, 28));
            gradLodo.setColorAt(0.3, QColor(68, 42, 18));
            gradLodo.setColorAt(1.0, QColor(42, 26, 10));
            p.fillRect(QRectF(pl.x, pl.y, pl.ancho, pl.alto), gradLodo);
            p.fillRect(QRectF(pl.x, pl.y, pl.ancho, 6.0), QColor(112, 76, 36));
            p.setBrush(QColor(135, 92, 46));
            p.setPen(Qt::NoPen);
            for (int bx = (int)pl.x + 22; bx < (int)(pl.x + pl.ancho - 20); bx += 38) {
                double rBurb = 4.0 + 2.0 * std::sin(contadorAnimacion * 0.12 + bx);
                p.drawEllipse(QPointF(bx, pl.y + 5.0), rBurb, rBurb * 0.65);
            }
        } else if (pl.tipoTerreno == 1) {
            // Rieles elevados sobre vigas y durmientes de madera
            p.fillRect(QRectF(pl.x, pl.y + 5, pl.ancho, pl.alto - 5), QColor(64, 72, 84));
            p.fillRect(QRectF(pl.x, pl.y, pl.ancho, 5), QColor(185, 198, 214));
            for (int tx = (int)pl.x + 6; tx < (int)(pl.x + pl.ancho - 8); tx += 16) {
                p.fillRect(QRectF(tx, pl.y + 5, 7, pl.alto - 3), QColor(112, 68, 30));
            }
        } else {
            // Tierra del Corte de Culebra con estratos y pasto detallado
            QLinearGradient gradTierra(0, pl.y, 0, pl.y + pl.alto);
            gradTierra.setColorAt(0.0, QColor(132, 82, 40));
            gradTierra.setColorAt(1.0, QColor(78, 46, 20));
            p.fillRect(QRectF(pl.x, pl.y, pl.ancho, pl.alto), gradTierra);
            p.fillRect(QRectF(pl.x, pl.y, pl.ancho, 10.0), QColor(42, 152, 48));
            p.fillRect(QRectF(pl.x, pl.y + 10.0, pl.ancho, 4.0), QColor(28, 108, 34));
            p.setBrush(QColor(98, 58, 26));
            p.setPen(Qt::NoPen);
            for (int rx = (int)pl.x + 18; rx < (int)(pl.x + pl.ancho - 20); rx += 48) {
                p.drawRoundedRect(QRectF(rx, pl.y + 24, 18, 10), 4, 4);
                p.drawRoundedRect(QRectF(rx + 22, pl.y + 44, 14, 9), 3, 3);
            }
        }
    }

    // 4. Estacion final y Locomotora de vapor de 1903 (x = 2470)
    if (cacheSprites.count("locomotora.png")) {
        p.drawPixmap(2468, 354, 132, 88, cacheSprites["locomotora.png"]);
    } else {
        p.fillRect(QRectF(2480, 355, 115, 85), QColor(45, 52, 64));
    }
    // Humo de vapor animado saliendo de la chimenea de la locomotora
    p.setBrush(QColor(240, 245, 250, 170));
    p.setPen(Qt::NoPen);
    for (int h = 0; h < 3; h++) {
        double dyHumo = std::fmod(contadorAnimacion * 0.9 + h * 18.0, 52.0);
        p.drawEllipse(QPointF(2502 + h * 6, 348 - dyHumo), 8 + h * 4, 7 + h * 3);
    }

    p.setPen(QColor(20, 54, 93));
    p.setFont(QFont("Segoe UI", 8, QFont::Bold));
    p.drawText(QRectF(2450, 326, 165, 20), Qt::AlignCenter,
               QString("TREN A COLON (%1/%2)").arg(motor->getFragmentosRecolectados()).arg(motor->getFragmentosMeta()));

    if (sonic->getX() >= 2380.0 && motor->getFragmentosRecolectados() < motor->getFragmentosMeta()) {
        p.fillRect(QRectF(2340, 290, 250, 28), QColor(220, 38, 38, 225));
        p.setPen(Qt::white);
        p.drawText(QRectF(2340, 290, 250, 28), Qt::AlignCenter,
                   QString("¡Faltan %1 telegramas para abordar!").arg(motor->getFragmentosMeta() - motor->getFragmentosRecolectados()));
    }

    // 5. Gruas francesas con estructura metalica y pendulo oscilante (Fisica 2)
    const std::vector<ObstaculoPendulo*>& pends = motor->getPendulos();
    for (size_t i = 0; i < pends.size(); i++) {
        ObstaculoPendulo* pd = pends[i];
        // Torreta superior de la grua
        p.fillRect(QRectF(pd->getPivoteX() - 42, pd->getPivoteY() - 14, 84, 14), QColor(52, 60, 72));
        p.setPen(QPen(QColor(180, 190, 205), 2));
        p.drawRect(QRectF(pd->getPivoteX() - 42, pd->getPivoteY() - 14, 84, 14));
        // Cadena del pendulo
        p.setPen(QPen(QColor(78, 52, 24), 3, Qt::DashLine));
        p.drawLine((int)pd->getPivoteX(), (int)pd->getPivoteY(),
                   (int)(pd->getX() + pd->getAncho() * 0.5), (int)(pd->getY() + pd->getAlto() * 0.5));
        // Bloque de acero remachado
        p.setBrush(QColor(118, 128, 144));
        p.setPen(QPen(QColor(32, 38, 48), 2));
        p.drawRoundedRect(QRectF(pd->getX(), pd->getY(), pd->getAncho(), pd->getAlto()), 4, 4);
        p.setPen(QPen(QColor(220, 175, 40), 2));
        p.drawLine((int)pd->getX() + 6, (int)pd->getY() + 6, (int)(pd->getX() + pd->getAncho() - 6), (int)(pd->getY() + pd->getAlto() - 6));
    }

    // 6. Items recolectables
    const std::vector<ItemRecolectable*>& items = motor->getItems();
    for (size_t i = 0; i < items.size(); i++) {
        ItemRecolectable* it = items[i];
        if (!it->estaActiva()) continue;
        std::string sp = "anillo.png";
        if (it->getTipoItem() == ItemRecolectable::TIPO_TELEGRAMA) sp = "telegrama.png";
        else if (it->getTipoItem() == ItemRecolectable::TIPO_CHILIDOG_VELOZ) sp = "chilidog.png";
        else if (it->getTipoItem() == ItemRecolectable::TIPO_BLINDAJE_PESADO) sp = "blindaje.png";

        if (cacheSprites.count(sp)) {
            p.drawPixmap((int)it->getX(), (int)it->getY(), (int)it->getAncho() + 4, (int)it->getAlto() + 4, cacheSprites[sp]);
        }
    }

    // 7. Sonic animado (con volteo horizontal automatico si corre hacia atras y salto en bolita)
    if (sonic->esHiperVeloz()) {
        p.setBrush(QColor(255, 165, 0, 115));
        p.setPen(Qt::NoPen);
        p.drawEllipse(QRectF(sonic->getX() - 8, sonic->getY() - 8, sonic->getAncho() + 16, sonic->getAlto() + 16));
    } else if (sonic->esAcorazado()) {
        p.setBrush(QColor(180, 210, 240, 130));
        p.setPen(QPen(QColor(56, 189, 248), 2));
        p.drawEllipse(QRectF(sonic->getX() - 8, sonic->getY() - 8, sonic->getAncho() + 16, sonic->getAlto() + 16));
    }

    QPixmap spSonic = obtenerSpriteSonic(sonic);
    if (!spSonic.isNull()) {
        p.drawPixmap((int)sonic->getX() - 4, (int)sonic->getY() - 4, (int)sonic->getAncho() + 8, (int)sonic->getAlto() + 8, spSonic);
    }

    p.restore();
}

void LienzoJuego::dibujarNivel2(QPainter& p) {
    // 1. Mar Caribe con ondas animadas
    QLinearGradient mar(0, 0, 0, height());
    mar.setColorAt(0.0, QColor(16, 78, 132));
    mar.setColorAt(1.0, QColor(28, 118, 178));
    p.fillRect(rect(), mar);

    p.setPen(QPen(QColor(135, 206, 250, 75), 2));
    for (int wy = 25; wy < 520; wy += 36) {
        int offset = (int)(12.0 * std::sin(contadorAnimacion * 0.06 + wy));
        for (int wx = 20; wx < 920; wx += 95) {
            p.drawArc(wx + offset, wy, 48, 12, 0, 180 * 16);
        }
    }

    // 2. Casco detallado del Acorazado USS Nashville en la bahia superior
    p.setBrush(QColor(64, 74, 88));
    p.setPen(QPen(QColor(30, 36, 46), 3));
    p.drawRoundedRect(QRectF(150, 44, 660, 96), 28, 28);
    p.setBrush(QColor(90, 102, 118));
    p.drawRoundedRect(QRectF(180, 54, 600, 74), 18, 18);

    // Chimeneas y cubierta del buque
    p.setBrush(QColor(42, 48, 58));
    p.drawEllipse(QRectF(315, 68, 34, 34));
    p.drawEllipse(QRectF(365, 68, 34, 34));
    p.setPen(Qt::white);
    p.setFont(QFont("Segoe UI", 9, QFont::Bold));
    p.drawText(QRectF(195, 58, 220, 20), "ACORAZADO USS NASHVILLE");

    // 3. Muelle de madera del Puerto de Colon (con tablones y pilotes)
    p.setBrush(QColor(176, 134, 84));
    p.setPen(QPen(QColor(78, 48, 20), 6));
    p.drawRect(QRectF(110, 150, 740, 335));

    // Lineas de tablones de madera del muelle
    p.setPen(QPen(QColor(142, 102, 58, 140), 1));
    for (int ty = 168; ty < 480; ty += 18) {
        p.drawLine(114, ty, 846, ty);
    }
    // Bolardos de amarre en los bordes del muelle
    p.setBrush(QColor(52, 58, 68));
    p.setPen(QPen(QColor(25, 30, 38), 2));
    for (int bx = 135; bx <= 825; bx += 115) {
        p.drawEllipse(QRectF(bx - 6, 154, 12, 12));
        p.drawEllipse(QRectF(bx - 6, 468, 12, 12));
    }

    // Zona central de impacto contra la torreta naval
    p.fillRect(QRectF(405, 150, 150, 14), QColor(239, 68, 68, 210));
    p.setPen(Qt::white);
    p.setFont(QFont("Segoe UI", 7, QFont::Bold));
    p.drawText(QRectF(390, 150, 180, 14), Qt::AlignCenter, "ZONA IMPACTO AL BARCO (ESPACIO)");

    // Barricadas reflectoras interiores
    const std::vector<PlataformaTerreno>& plats = motor->getPlataformas();
    for (size_t i = 0; i < plats.size(); i++) {
        const PlataformaTerreno& b = plats[i];
        p.fillRect(QRectF(b.x, b.y, b.ancho, b.alto), QColor(68, 78, 92));
        p.setPen(QPen(QColor(56, 189, 248), 2));
        p.drawRect(QRectF(b.x, b.y, b.ancho, b.alto));
        p.setPen(Qt::white);
        p.drawText(QRectF(b.x, b.y, b.ancho, b.alto), Qt::AlignCenter, "ESCUDOS REBOTE");
    }

    // 4. Las 3 Torres telegraficas
    const std::vector<TorreTelegrafo*>& torres = motor->getTorres();
    for (size_t i = 0; i < torres.size(); i++) {
        TorreTelegrafo* t = torres[i];
        if (t->estaActivada()) {
            p.setBrush(QColor(46, 213, 115, 145));
            p.setPen(QPen(QColor(46, 213, 115), 2));
            p.drawEllipse(QRectF(t->getX() - 8, t->getY() - 8, t->getAncho() + 16, t->getAlto() + 16));
        } else {
            p.setBrush(QColor(239, 68, 68, 85));
            p.setPen(QPen(QColor(239, 68, 68), 1));
            p.drawEllipse(QRectF(t->getX() - 6, t->getY() - 6, t->getAncho() + 12, t->getAlto() + 12));
        }
        std::string spTorre = t->estaActivada() ? "torre_activa.png" : "torre_telegrafo.png";
        if (cacheSprites.count(spTorre)) {
            p.drawPixmap((int)t->getX(), (int)t->getY(), (int)t->getAncho(), (int)t->getAlto(), cacheSprites[spTorre]);
        }
        p.setPen(QColor(15, 23, 42));
        p.drawText(QRectF(t->getX() - 32, t->getY() + t->getAlto() + 2, 110, 14), Qt::AlignCenter,
                   t->estaActivada() ? "TORRE ACTIVA" : "GOLPEA (ESPACIO)");
    }

    // 5. Items en el muelle
    const std::vector<ItemRecolectable*>& items = motor->getItems();
    for (size_t i = 0; i < items.size(); i++) {
        ItemRecolectable* it = items[i];
        if (!it->estaActiva()) continue;
        std::string sp = "anillo.png";
        if (it->getTipoItem() == ItemRecolectable::TIPO_CHILIDOG_VELOZ) sp = "chilidog.png";
        else if (it->getTipoItem() == ItemRecolectable::TIPO_BLINDAJE_PESADO) sp = "blindaje.png";
        if (cacheSprites.count(sp)) {
            p.drawPixmap((int)it->getX(), (int)it->getY(), (int)it->getAncho() + 4, (int)it->getAlto() + 4, cacheSprites[sp]);
        }
    }

    // 6. Agente Inteligente (Torreta Naval)
    AgenteArtillero* ag = motor->getAgenteNaval();
    if (ag != nullptr) {
        if (cacheSprites.count("torreta.png")) {
            p.drawPixmap((int)ag->getX(), (int)ag->getY(), (int)ag->getAncho(), (int)ag->getAlto(), cacheSprites["torreta.png"]);
        }
        p.fillRect(QRectF(ag->getX() - 12, ag->getY() - 14, 100, 10), QColor(30, 41, 59));
        p.fillRect(QRectF(ag->getX() - 12, ag->getY() - 14, ag->getResistenciaBlindaje() * 20, 10), QColor(239, 68, 68));

        const char* nombresDir[5] = {"QUIETO", "NORTE (W)", "SUR (S)", "ESTE (D)", "OESTE (A)"};
        int dirPref = ag->obtenerDireccionMasProbable();
        int pct = (int)(ag->obtenerPesoDireccion(dirPref) * 100.0);
        p.setPen(QColor(240, 245, 255));
        p.setFont(QFont("Segoe UI", 8, QFont::Bold));
        p.drawText(QRectF(540, 56, 235, 72),
                   QString("AGENTE INTELIGENTE (TORRETA):\n"
                           "1. Percepcion: Cuadrante %1\n"
                           "2. Razonamiento: Mira (%2, %3)\n"
                           "4. Aprendizaje: Esquive %4 (%5%)")
                       .arg(ag->getCuadranteDetectado())
                       .arg((int)ag->getObjetivoPredichoX())
                       .arg((int)ag->getObjetivoPredichoY())
                       .arg(nombresDir[dirPref])
                       .arg(pct));

        p.setPen(QPen(QColor(235, 64, 52, 200), 2, Qt::DashLine));
        p.setBrush(Qt::NoBrush);
        p.drawEllipse(QPointF(ag->getObjetivoPredichoX(), ag->getObjetivoPredichoY()), 20, 20);
    }

    // 7. Proyectiles de mortero y sombras
    const std::vector<ProyectilMortero*>& proys = motor->getProyectiles();
    for (size_t i = 0; i < proys.size(); i++) {
        ProyectilMortero* pr = proys[i];
        if (!pr->estaActiva()) continue;
        double cx = pr->getX() + pr->getAncho() * 0.5;
        double cy = pr->getY() + pr->getAlto() * 0.5;
        double rSombra = pr->calcularRadioSombra();

        p.setBrush(QColor(20, 20, 20, 130));
        p.setPen(QPen(QColor(220, 40, 40, 190), 2));
        p.drawEllipse(QPointF(cx, cy), rSombra, rSombra);

        if (!pr->verificarImpactoEnMuelle()) {
            p.setBrush(QColor(30, 35, 42));
            p.setPen(QPen(QColor(245, 140, 30), 2));
            p.drawEllipse(QPointF(cx, cy - pr->getAlturaZ() * 0.35), 9, 9);
        } else {
            p.setBrush(QColor(255, 120, 20, 210));
            p.drawEllipse(QPointF(cx, cy), pr->getRadioImpacto(), pr->getRadioImpacto());
        }
    }

    // 8. Sonic animado en vista cenital
    PersonajeSonic* sonic = motor->getSonic();
    if (sonic->estaEnSpinDash() || sonic->esHiperVeloz() || sonic->esAcorazado()) {
        QColor colHalo = sonic->estaEnSpinDash() ? QColor(56, 189, 248, 155)
                                                 : (sonic->esHiperVeloz() ? QColor(255, 165, 0, 130) : QColor(180, 210, 240, 140));
        p.setBrush(colHalo);
        p.setPen(QPen(Qt::white, 2));
        p.drawEllipse(QRectF(sonic->getX() - 6, sonic->getY() - 6, sonic->getAncho() + 12, sonic->getAlto() + 12));
    }

    QPixmap spSonic = obtenerSpriteSonic(sonic);
    if (!spSonic.isNull()) {
        p.drawPixmap((int)sonic->getX() - 4, (int)sonic->getY() - 4, (int)sonic->getAncho() + 8, (int)sonic->getAlto() + 8, spSonic);
    }

    if (motor->hayRafagaViento()) {
        p.setPen(QPen(QColor(195, 240, 255, 200), 2, Qt::DashLine));
        for (int wy = 180; wy <= 450; wy += 45) {
            int dxW = (contadorAnimacion * 8) % 60;
            p.drawLine(130 + dxW, wy, 780 + dxW, wy);
        }
    }
}

void LienzoJuego::dibujarHUD(QPainter& p) {
    p.fillRect(QRectF(0, 0, width(), 42), QColor(15, 23, 42, 230));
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
