#ifndef VENTANAPRINCIPAL_H
#define VENTANAPRINCIPAL_H

#include <QMainWindow>
#include <QTimer>
#include <QPushButton>
#include <QComboBox>
#include <QLabel>
#include <QKeyEvent>
#include "motornivel.h"
#include "lienzojuego.h"
#include "gestoraudio.h"

class VentanaPrincipal : public QMainWindow {
    Q_OBJECT
private:
    MotorNivel* motor;
    LienzoJuego* lienzo;
    GestorAudio* audio;
    QTimer* timerSimulacion;

    QPushButton* btnNivel1;
    QPushButton* btnNivel2;
    QComboBox* comboDificultad;
    QLabel* lblEstado;

    bool teclaIzq;
    bool teclaDer;
    bool teclaArr;
    bool teclaAba;

private slots:
    void iniciarNivel1();
    void iniciarNivel2();
    void cicloJuego();

protected:
    virtual void keyPressEvent(QKeyEvent* event) override;
    virtual void keyReleaseEvent(QKeyEvent* event) override;

public:
    explicit VentanaPrincipal(QWidget* parent = nullptr);
    virtual ~VentanaPrincipal();
};

#endif
