#include <QApplication>
#include <QMessageBox>
#include "ventanaprincipal.h"
#include "excepcionjuego.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    try {
        VentanaPrincipal ventana;
        ventana.show();
        return app.exec();
    } catch (const ExcepcionJuego& ex) {
        QMessageBox::critical(nullptr, "Error del Juego", QString::fromUtf8(ex.what()));
        return ex.getCodigoError();
    } catch (const std::exception& ex) {
        QMessageBox::critical(nullptr, "Error Inesperado", QString::fromUtf8(ex.what()));
        return 1;
    }
}
