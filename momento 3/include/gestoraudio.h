#ifndef GESTORAUDIO_H
#define GESTORAUDIO_H

#include <QObject>
#include <QSoundEffect>
#include <string>

class GestorAudio : public QObject {
    Q_OBJECT
private:
    QSoundEffect efectoMusica;
    QSoundEffect efectoSalto;
    QSoundEffect efectoItem;
    QSoundEffect efectoExplosion;
    std::string rutaBaseAudio;

    void localizarCarpetaAudio();

public:
    explicit GestorAudio(QObject* parent = nullptr);
    virtual ~GestorAudio();

    void iniciarMusicaFondo();
    void detenerMusicaFondo();
    void reproducirSalto();
    void reproducirItem();
    void reproducirExplosion();
};

#endif
