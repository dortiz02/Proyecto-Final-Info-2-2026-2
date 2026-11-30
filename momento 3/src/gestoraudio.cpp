#include "gestoraudio.h"
#include <QFileInfo>
#include <QCoreApplication>
#include <QUrl>

GestorAudio::GestorAudio(QObject* parent)
    : QObject(parent), rutaBaseAudio("assets/audio/") {
    localizarCarpetaAudio();

    QString rutaMusica = QString::fromUtf8((rutaBaseAudio + "musica_fondo.wav").c_str());
    if (QFileInfo::exists(rutaMusica)) {
        efectoMusica.setSource(QUrl::fromLocalFile(QFileInfo(rutaMusica).absoluteFilePath()));
        efectoMusica.setLoopCount(QSoundEffect::Infinite);
        efectoMusica.setVolume(0.28f);
    }

    QString rutaSalto = QString::fromUtf8((rutaBaseAudio + "salto.wav").c_str());
    if (QFileInfo::exists(rutaSalto)) {
        efectoSalto.setSource(QUrl::fromLocalFile(QFileInfo(rutaSalto).absoluteFilePath()));
        efectoSalto.setVolume(0.50f);
    }

    QString rutaItem = QString::fromUtf8((rutaBaseAudio + "item.wav").c_str());
    if (QFileInfo::exists(rutaItem)) {
        efectoItem.setSource(QUrl::fromLocalFile(QFileInfo(rutaItem).absoluteFilePath()));
        efectoItem.setVolume(0.55f);
    }

    QString rutaExp = QString::fromUtf8((rutaBaseAudio + "explosion.wav").c_str());
    if (QFileInfo::exists(rutaExp)) {
        efectoExplosion.setSource(QUrl::fromLocalFile(QFileInfo(rutaExp).absoluteFilePath()));
        efectoExplosion.setVolume(0.60f);
    }
}

GestorAudio::~GestorAudio() {
}

void GestorAudio::localizarCarpetaAudio() {
    QString appDir = QCoreApplication::applicationDirPath();
    const int CANT_RUTAS = 12;
    QString candidatos[CANT_RUTAS] = {
        "assets/audio/",
        "../assets/audio/",
        "../../assets/audio/",
        "../../../assets/audio/",
        "../../../../assets/audio/",
        "momento 3/assets/audio/",
        "../momento 3/assets/audio/",
        appDir + "/assets/audio/",
        appDir + "/../assets/audio/",
        appDir + "/../../assets/audio/",
        appDir + "/../../../assets/audio/",
        appDir + "/../../../../assets/audio/"
    };
    for (int i = 0; i < CANT_RUTAS; i++) {
        if (QFileInfo::exists(candidatos[i] + "musica_fondo.wav")) {
            rutaBaseAudio = candidatos[i].toStdString();
            break;
        }
    }
}

void GestorAudio::iniciarMusicaFondo() {
    if (!efectoMusica.isPlaying()) {
        efectoMusica.play();
    }
}

void GestorAudio::detenerMusicaFondo() {
    efectoMusica.stop();
}

void GestorAudio::reproducirSalto() {
    efectoSalto.play();
}

void GestorAudio::reproducirItem() {
    efectoItem.play();
}

void GestorAudio::reproducirExplosion() {
    efectoExplosion.play();
}
