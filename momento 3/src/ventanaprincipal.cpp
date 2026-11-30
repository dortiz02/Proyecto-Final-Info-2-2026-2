#include "ventanaprincipal.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QFont>

VentanaPrincipal::VentanaPrincipal(QWidget* parent)
    : QMainWindow(parent), motor(new MotorNivel()), lienzo(nullptr),
      audio(new GestorAudio(this)), timerSimulacion(new QTimer(this)),
      pilaPantallas(nullptr), nivelSeleccionado(1),
      teclaIzq(false), teclaDer(false), teclaArr(false), teclaAba(false) {
    setWindowTitle("Sonic 1903: Operacion Istmo de Panama - Informatica II");
    resize(980, 620);

    pilaPantallas = new QStackedWidget(this);
    pilaPantallas->addWidget(crearPantallaInicio());         // indice 0: Menu Principal
    pilaPantallas->addWidget(crearPantallaSeleccionNivel()); // indice 1: Seleccionar Nivel
    pilaPantallas->addWidget(crearPantallaDificultad());     // indice 2: Seleccionar Dificultad
    pilaPantallas->addWidget(crearPantallaJuego());          // indice 3: Juego activo

    setCentralWidget(pilaPantallas);

    connect(timerSimulacion, &QTimer::timeout, this, &VentanaPrincipal::cicloJuego);
    mostrarMenuInicio();
}

VentanaPrincipal::~VentanaPrincipal() {
    timerSimulacion->stop();
    delete motor;
}

QWidget* VentanaPrincipal::crearPantallaInicio() {
    QWidget* pagina = new QWidget(this);
    pagina->setStyleSheet("background-color: #0f172a; color: #f8fafc;");

    QVBoxLayout* layout = new QVBoxLayout(pagina);
    layout->setAlignment(Qt::AlignCenter);
    layout->setSpacing(18);

    QLabel* lblSub = new QLabel("UNIVERSIDAD DE ANTIOQUIA - INFORMATICA II (2026-2)", pagina);
    lblSub->setAlignment(Qt::AlignCenter);
    lblSub->setStyleSheet("color: #38bdf8; font-size: 13px; font-weight: bold;");

    QLabel* lblTitulo = new QLabel("SONIC 1903\nOPERACION ISTMO DE PANAMA", pagina);
    lblTitulo->setAlignment(Qt::AlignCenter);
    lblTitulo->setStyleSheet("color: #facc15; font-size: 32px; font-weight: bold;");

    QLabel* lblDesc = new QLabel(
        "3 de Noviembre de 1903: Recorre la selva del Darien para entregar los telegramas\n"
        "al ferrocarril y reactiva las torres de comunicacion frente al bloqueo naval en Colon.",
        pagina
    );
    lblDesc->setAlignment(Qt::AlignCenter);
    lblDesc->setStyleSheet("color: #cbd5e1; font-size: 14px;");

    btnMenuJugar = new QPushButton("JUGAR", pagina);
    btnMenuJugar->setFixedSize(260, 52);
    btnMenuJugar->setStyleSheet(
        "QPushButton { background-color: #2563eb; color: white; font-size: 18px; font-weight: bold; border-radius: 6px; }"
        "QPushButton:hover { background-color: #1d4ed8; }"
    );

    btnMenuSalir = new QPushButton("SALIR", pagina);
    btnMenuSalir->setFixedSize(260, 42);
    btnMenuSalir->setStyleSheet(
        "QPushButton { background-color: #334155; color: white; font-size: 14px; font-weight: bold; border-radius: 6px; }"
        "QPushButton:hover { background-color: #475569; }"
    );

    layout->addWidget(lblSub);
    layout->addWidget(lblTitulo);
    layout->addWidget(lblDesc);
    layout->addSpacing(15);
    layout->addWidget(btnMenuJugar, 0, Qt::AlignCenter);
    layout->addWidget(btnMenuSalir, 0, Qt::AlignCenter);

    connect(btnMenuJugar, &QPushButton::clicked, this, &VentanaPrincipal::mostrarSeleccionNivel);
    connect(btnMenuSalir, &QPushButton::clicked, this, &QWidget::close);

    return pagina;
}

QWidget* VentanaPrincipal::crearPantallaSeleccionNivel() {
    QWidget* pagina = new QWidget(this);
    pagina->setStyleSheet("background-color: #0f172a; color: #f8fafc;");

    QVBoxLayout* layout = new QVBoxLayout(pagina);
    layout->setAlignment(Qt::AlignCenter);
    layout->setSpacing(16);

    QLabel* lblTitulo = new QLabel("SELECCIONA EL NIVEL", pagina);
    lblTitulo->setAlignment(Qt::AlignCenter);
    lblTitulo->setStyleSheet("color: #facc15; font-size: 26px; font-weight: bold;");

    btnSelNivel1 = new QPushButton(
        "NIVEL 1: SELVA DEL DARIEN Y CORTE DE CULEBRA (Vista Lateral 2D)\n"
        "Recoge los 5 fragmentos del telegrama, esquiva las lianas y alcanza la locomotora.",
        pagina
    );
    btnSelNivel1->setFixedSize(620, 74);
    btnSelNivel1->setStyleSheet(
        "QPushButton { background-color: #15803d; color: white; font-size: 14px; font-weight: bold; border-radius: 6px; }"
        "QPushButton:hover { background-color: #166534; }"
    );

    btnSelNivel2 = new QPushButton(
        "NIVEL 2: BLOQUEO NAVAL EN EL MUELLE DE COLON (Vista Cenital 2.5D)\n"
        "Activa las 3 torres de telegrafo con Spin Dash y derrota al Agente Artillero naval.",
        pagina
    );
    btnSelNivel2->setFixedSize(620, 74);
    btnSelNivel2->setStyleSheet(
        "QPushButton { background-color: #0369a1; color: white; font-size: 14px; font-weight: bold; border-radius: 6px; }"
        "QPushButton:hover { background-color: #075985; }"
    );

    btnVolverInicio = new QPushButton("Volver al Menu Principal", pagina);
    btnVolverInicio->setFixedSize(240, 40);
    btnVolverInicio->setStyleSheet(
        "QPushButton { background-color: #334155; color: white; font-size: 13px; border-radius: 6px; }"
        "QPushButton:hover { background-color: #475569; }"
    );

    layout->addWidget(lblTitulo);
    layout->addSpacing(10);
    layout->addWidget(btnSelNivel1, 0, Qt::AlignCenter);
    layout->addWidget(btnSelNivel2, 0, Qt::AlignCenter);
    layout->addSpacing(10);
    layout->addWidget(btnVolverInicio, 0, Qt::AlignCenter);

    connect(btnSelNivel1, &QPushButton::clicked, this, &VentanaPrincipal::elegirNivel1);
    connect(btnSelNivel2, &QPushButton::clicked, this, &VentanaPrincipal::elegirNivel2);
    connect(btnVolverInicio, &QPushButton::clicked, this, &VentanaPrincipal::mostrarMenuInicio);

    return pagina;
}

QWidget* VentanaPrincipal::crearPantallaDificultad() {
    QWidget* pagina = new QWidget(this);
    pagina->setStyleSheet("background-color: #0f172a; color: #f8fafc;");

    QVBoxLayout* layout = new QVBoxLayout(pagina);
    layout->setAlignment(Qt::AlignCenter);
    layout->setSpacing(16);

    QLabel* lblTitulo = new QLabel("SELECCIONA LA DIFICULTAD", pagina);
    lblTitulo->setAlignment(Qt::AlignCenter);
    lblTitulo->setStyleSheet("color: #facc15; font-size: 26px; font-weight: bold;");

    lblNivelElegido = new QLabel("Mision seleccionada: Nivel 1", pagina);
    lblNivelElegido->setAlignment(Qt::AlignCenter);
    lblNivelElegido->setStyleSheet("color: #38bdf8; font-size: 16px; font-weight: bold;");

    btnDifNormal = new QPushButton(
        "CADETE (Dificultad Normal)\n"
        "Gravedad estandar en lianas, viento moderado y cadencia normal de artilleria.",
        pagina
    );
    btnDifNormal->setFixedSize(600, 72);
    btnDifNormal->setStyleSheet(
        "QPushButton { background-color: #2563eb; color: white; font-size: 14px; font-weight: bold; border-radius: 6px; }"
        "QPushButton:hover { background-color: #1d4ed8; }"
    );

    btnDifVeterano = new QPushButton(
        "VETERANO DEL ISTMO (Dificultad Alta)\n"
        "Oscilacion rapida de pendulos, rafagas fuertes de viento y Agente IA de adaptacion rapida.",
        pagina
    );
    btnDifVeterano->setFixedSize(600, 72);
    btnDifVeterano->setStyleSheet(
        "QPushButton { background-color: #b91c1c; color: white; font-size: 14px; font-weight: bold; border-radius: 6px; }"
        "QPushButton:hover { background-color: #991b1b; }"
    );

    btnVolverNiveles = new QPushButton("Volver a Seleccion de Nivel", pagina);
    btnVolverNiveles->setFixedSize(240, 40);
    btnVolverNiveles->setStyleSheet(
        "QPushButton { background-color: #334155; color: white; font-size: 13px; border-radius: 6px; }"
        "QPushButton:hover { background-color: #475569; }"
    );

    layout->addWidget(lblTitulo);
    layout->addWidget(lblNivelElegido);
    layout->addSpacing(8);
    layout->addWidget(btnDifNormal, 0, Qt::AlignCenter);
    layout->addWidget(btnDifVeterano, 0, Qt::AlignCenter);
    layout->addSpacing(10);
    layout->addWidget(btnVolverNiveles, 0, Qt::AlignCenter);

    connect(btnDifNormal, &QPushButton::clicked, this, &VentanaPrincipal::comenzarPartidaNormal);
    connect(btnDifVeterano, &QPushButton::clicked, this, &VentanaPrincipal::comenzarPartidaVeterano);
    connect(btnVolverNiveles, &QPushButton::clicked, this, &VentanaPrincipal::mostrarSeleccionNivel);

    return pagina;
}

QWidget* VentanaPrincipal::crearPantallaJuego() {
    QWidget* pagina = new QWidget(this);
    QVBoxLayout* layoutPrincipal = new QVBoxLayout(pagina);

    QHBoxLayout* barraControl = new QHBoxLayout();
    btnVolverMenu = new QPushButton("Menu Principal", pagina);
    btnNivel1 = new QPushButton("Nivel 1: Darien", pagina);
    btnNivel2 = new QPushButton("Nivel 2: Colon", pagina);
    comboDificultad = new QComboBox(pagina);
    comboDificultad->addItem("Dificultad: Cadete (Normal)");
    comboDificultad->addItem("Dificultad: Veterano del Istmo");
    lblEstado = new QLabel("A/D/W/S o Flechas | Espacio: Saltar / Spin Dash | R: Reiniciar", pagina);

    btnVolverMenu->setFocusPolicy(Qt::NoFocus);
    btnNivel1->setFocusPolicy(Qt::NoFocus);
    btnNivel2->setFocusPolicy(Qt::NoFocus);
    comboDificultad->setFocusPolicy(Qt::NoFocus);

    barraControl->addWidget(btnVolverMenu);
    barraControl->addWidget(btnNivel1);
    barraControl->addWidget(btnNivel2);
    barraControl->addWidget(comboDificultad);
    barraControl->addWidget(lblEstado);

    lienzo = new LienzoJuego(motor, pagina);
    layoutPrincipal->addLayout(barraControl);
    layoutPrincipal->addWidget(lienzo, 1);

    connect(btnVolverMenu, &QPushButton::clicked, this, &VentanaPrincipal::mostrarMenuInicio);
    connect(btnNivel1, &QPushButton::clicked, this, &VentanaPrincipal::iniciarNivel1);
    connect(btnNivel2, &QPushButton::clicked, this, &VentanaPrincipal::iniciarNivel2);

    return pagina;
}

void VentanaPrincipal::mostrarMenuInicio() {
    timerSimulacion->stop();
    audio->detenerMusicaFondo();
    teclaIzq = teclaDer = teclaArr = teclaAba = false;
    pilaPantallas->setCurrentIndex(0);
}

void VentanaPrincipal::mostrarSeleccionNivel() {
    timerSimulacion->stop();
    pilaPantallas->setCurrentIndex(1);
}

void VentanaPrincipal::elegirNivel1() {
    nivelSeleccionado = 1;
    lblNivelElegido->setText("Mision seleccionada: Nivel 1 - Selva del Darien y Corte de Culebra");
    pilaPantallas->setCurrentIndex(2);
}

void VentanaPrincipal::elegirNivel2() {
    nivelSeleccionado = 2;
    lblNivelElegido->setText("Mision seleccionada: Nivel 2 - Bloqueo Naval en el Muelle de Colon");
    pilaPantallas->setCurrentIndex(2);
}

void VentanaPrincipal::comenzarPartidaNormal() {
    comboDificultad->setCurrentIndex(0);
    pilaPantallas->setCurrentIndex(3);
    if (nivelSeleccionado == 1) iniciarNivel1();
    else iniciarNivel2();
}

void VentanaPrincipal::comenzarPartidaVeterano() {
    comboDificultad->setCurrentIndex(1);
    pilaPantallas->setCurrentIndex(3);
    if (nivelSeleccionado == 1) iniciarNivel1();
    else iniciarNivel2();
}

void VentanaPrincipal::iniciarNivel1() {
    teclaIzq = teclaDer = teclaArr = teclaAba = false;
    nivelSeleccionado = 1;
    motor->iniciarNivel(1, comboDificultad->currentIndex());
    lblEstado->setText("Nivel 1: Recoge los 5 telegramas y llega al tren antes de que acabe el tiempo.");
    audio->iniciarMusicaFondo();
    if (!timerSimulacion->isActive()) {
        timerSimulacion->start(16);
    }
    setFocus();
}

void VentanaPrincipal::iniciarNivel2() {
    teclaIzq = teclaDer = teclaArr = teclaAba = false;
    nivelSeleccionado = 2;
    motor->iniciarNivel(2, comboDificultad->currentIndex());
    lblEstado->setText("Nivel 2: Activa las 3 torres con Spin Dash (Espacio) y destruye la torreta naval.");
    audio->iniciarMusicaFondo();
    if (!timerSimulacion->isActive()) {
        timerSimulacion->start(16);
    }
    setFocus();
}

void VentanaPrincipal::cicloJuego() {
    if (pilaPantallas->currentIndex() != 3) {
        return;
    }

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
    if (pilaPantallas->currentIndex() != 3) {
        return;
    }

    if (event->key() == Qt::Key_Escape) {
        mostrarMenuInicio();
        return;
    }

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
