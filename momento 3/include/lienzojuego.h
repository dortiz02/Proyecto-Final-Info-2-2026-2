#ifndef LIENZOJUEGO_H
#define LIENZOJUEGO_H

#include <QWidget>
#include <QPainter>
#include <QPixmap>
#include <map>
#include <string>
#include "motornivel.h"

class LienzoJuego : public QWidget {
    Q_OBJECT
private:
    MotorNivel* motor;
    std::map<std::string, QPixmap> cacheSprites;
    std::string rutaAssets;
    int contadorAnimacion;

    void cargarSprites();
    QPixmap obtenerSpriteSonic(const PersonajeSonic* sonic);
    void dibujarNivel1(QPainter& p);
    void dibujarNivel2(QPainter& p);
    void dibujarHUD(QPainter& p);

protected:
    virtual void paintEvent(QPaintEvent* event) override;

public:
    explicit LienzoJuego(MotorNivel* motorLogico, QWidget* parent = nullptr);
    virtual ~LienzoJuego();
};

#endif
