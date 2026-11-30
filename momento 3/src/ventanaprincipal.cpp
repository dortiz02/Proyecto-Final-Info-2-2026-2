#include "ventanaprincipal.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>

VentanaPrincipal::VentanaPrincipal(QWidget* parent)
    : QMainWindow(parent), motor(new MotorNivel()), lienzo(nullptr),
      audio(new GestorAudio(this)), timerSimulacion(new QTimer(this)),
      teclaIzq(false), teclaDer(false), teclaArr(false), teclaAba(false) {
    setWindowTitle("Sonic 1903: Operacion Istmo de Panama - Informatica II");
    resize(980, 620);

    QWidget* central = new QWidget(this);
    QVBoxLayout* layoutPrincipal = new QVBoxLayout(central);

    QHBoxLayout* barraControl = new QHBoxLayout();
    btnNivel1 = new QPushButton("Nivel 1: Darien y Corte de Culebra", this);
    btnNivel2 = new QPushButton("Nivel 2: Bloqueo Naval en Colon", this);
    comboDificultad = new QComboBox(this);
    comboDificultad->addItem("Dificultad: Cadete (Normal)");
    comboDificultad->addItem("Dificultad: Veterano del Istmo (Viento + IA Adaptativa)");
    lblEstado = new QLabel("A/D/W/S o Flechas | Espacio: Saltar / Spin Dash | R: Reiniciar nivel", this);

    btnNivel1->setFocusPolicy(Qt::NoFocus);
    btnNivel2->setFocusPolicy(Qt::NoFocus);
    comboDificultad->setFocusPolicy(Qt::NoFocus);

    barraControl->addWidget(btnNivel1);
    barraControl->addWidget(btnNivel2);
    barraControl->addWidget(comboDificultad);
    barraControl->addWidget(lblEstado);

    lienzo = new LienzoJuego(motor, this);
    layoutPrincipal->addLayout(barraControl);
    layoutPrincipal->addWidget(lienzo, 1);
    setCentralWidget(central);

    connect(btnNivel1, &QPushButton::clicked, this, &VentanaPrincipal::iniciarNivel1);
    connect(btnNivel2, &QPushButton::clicked, this, &VentanaPrincipal::iniciarNivel2);
    connect(timerSimulacion, &QTimer::timeout, this, &VentanaPrincipal::cicloJuego);

    iniciarNivel1();
    timerSimulacion->start(16);
}

VentanaPrincipal::~VentanaPrincipal() {
    timerSimulacion->stop();
    delete motor;
}

void VentanaPrincipal::iniciarNivel1() {
    teclaIzq = teclaDer = teclaArr = teclaAba = false;
    motor->iniciarNivel(1, comboDificultad->currentIndex());
    lblEstado->setText("Nivel 1: Recoge los 5 telegramas y llega al tren antes de que acabe el tiempo.");
    audio->iniciarMusicaFondo();
    setFocus();
}

void VentanaPrincipal::iniciarNivel2() {
    teclaIzq = teclaDer = teclaArr = teclaAba = false;
    motor->iniciarNivel(2, comboDificultad->currentIndex());
    lblEstado->setText("Nivel 2: Activa las 3 torres con Spin Dash (Espacio) y destruye la torreta naval.");
    audio->iniciarMusicaFondo();
    setFocus();
}

void VentanaPrincipal::cicloJuego() {
    double dt = 0.016;
    PersonajeSonic* s = motor->getSonic();

    if (!motor->esVictoria() && !motor->esDerrota()) {
        if (motor->getNivelActual() == 1) {
            if (teclaIzq) s->acelerarHorizontal(-1, dt);
            if (teclaDer) s->acelerarHorizontal(1, dt);
        } else {
            int dx = (teclaDer ? 1 : 0) - (teclaIzq ? 1 : 0);
            int dy = (teclaAba ? 1 : 0) - (teclaArr ? 1 : 0);
            if (dx != 0 || dy != 0) {
                s->moverCenital(dx, dy, dt);
            }
        }
        motor->actualizar(dt);
    } else if (motor->esVictoria()) {
        if (motor->getNivelActual() == 1) {
            lblEstado->setText("¡Nivel 1 Completado! Presiona '2' o el boton Nivel 2 para ir al Puerto de Colon.");
        } else {
            lblEstado->setText("¡VICTORIA HISTORICA! Reactivaste las comunicaciones en Colon. Presiona R para jugar de nuevo.");
        }
    } else if (motor->esDerrota()) {
        lblEstado->setText("Mision fallida. Presiona la tecla 'R' para reintentar el nivel.");
    }

    if (motor->consumirEventoSalto()) audio->reproducirSalto();
    if (motor->consumirEventoItem()) audio->reproducirItem();
    if (motor->consumirEventoExplosion()) audio->reproducirExplosion();

    lienzo->update();
}

void VentanaPrincipal::keyPressEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_A || event->key() == Qt::Key_Left) teclaIzq = true;
    if (event->key() == Qt::Key_D || event->key() == Qt::Key_Right) teclaDer = true;
    if (event->key() == Qt::Key_W || event->key() == Qt::Key_Up) teclaArr = true;
    if (event->key() == Qt::Key_S || event->key() == Qt::Key_Down) teclaAba = true;

    if (event->key() == Qt::Key_R) {
        if (motor->getNivelActual() == 1) iniciarNivel1();
        else iniciarNivel2();
    } else if (event->key() == Qt::Key_2) {
        iniciarNivel2();
    } else if (event->key() == Qt::Key_1) {
        iniciarNivel1();
    }

    if (event->key() == Qt::Key_Space && !motor->esVictoria() && !motor->esDerrota()) {
        if (motor->getNivelActual() == 1) {
            if (motor->getSonic()->estaEnSuelo()) {
                motor->getSonic()->saltar();
                audio->reproducirSalto();
            }
        } else {
            double dx = (teclaDer ? 1.0 : 0.0) - (teclaIzq ? 1.0 : 0.0);
            double dy = (teclaAba ? 1.0 : 0.0) - (teclaArr ? 1.0 : 0.0);
            motor->getSonic()->activarSpinDash(dx, dy);
            audio->reproducirSalto();
        }
    }
}

void VentanaPrincipal::keyReleaseEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_A || event->key() == Qt::Key_Left) teclaIzq = false;
    if (event->key() == Qt::Key_D || event->key() == Qt::Key_Right) teclaDer = false;
    if (event->key() == Qt::Key_W || event->key() == Qt::Key_Up) teclaArr = false;
    if (event->key() == Qt::Key_S || event->key() == Qt::Key_Down) teclaAba = false;
}
