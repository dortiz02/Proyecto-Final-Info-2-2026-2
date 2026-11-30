#ifndef VENTANAPRINCIPAL_H
#define VENTANAPRINCIPAL_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QTimer>
#include <QPushButton>
#include <QComboBox>
#include <QLabel>
#include <QKeyEvent>
#include <QPaintEvent>
#include <QPixmap>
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
    QPixmap fondoMenu;

    QStackedWidget* pilaPantallas;
    int nivelSeleccionado;

    QPushButton* btnMenuJugar;
    QPushButton* btnMenuSalir;

    QPushButton* btnSelNivel1;
    QPushButton* btnSelNivel2;
    QPushButton* btnVolverInicio;

    QLabel* lblNivelElegido;
    QPushButton* btnDifNormal;
    QPushButton* btnDifVeterano;
    QPushButton* btnVolverNiveles;

    QPushButton* btnVolverMenu;
    QPushButton* btnNivel1;
    QPushButton* btnNivel2;
    QComboBox* comboDificultad;
    QLabel* lblEstado;

    bool teclaIzq;
    bool teclaDer;
    bool teclaArr;
    bool teclaAba;

    void cargarFondoMenu();
    QWidget* crearPantallaInicio();
    QWidget* crearPantallaSeleccionNivel();
    QWidget* crearPantallaDificultad();
    QWidget* crearPantallaJuego();

private slots:
    void mostrarMenuInicio();
    void mostrarSeleccionNivel();
    void elegirNivel1();
    void elegirNivel2();
    void comenzarPartidaNormal();
    void comenzarPartidaVeterano();
    void iniciarNivel1();
    void iniciarNivel2();
    void cicloJuego();

protected:
    virtual void paintEvent(QPaintEvent* event) override;
    virtual void keyPressEvent(QKeyEvent* event) override;
    virtual void keyReleaseEvent(QKeyEvent* event) override;

public:
    explicit VentanaPrincipal(QWidget* parent = nullptr);
    virtual ~VentanaPrincipal();
};

#endif
