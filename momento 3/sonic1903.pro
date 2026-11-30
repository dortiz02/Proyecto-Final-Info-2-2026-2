QT += core gui widgets multimedia

CONFIG += c++17
TARGET = sonic1903
TEMPLATE = app

INCLUDEPATH += include

SOURCES += \
    src/main.cpp \
    src/entidadfisica.cpp \
    src/excepcionjuego.cpp \
    src/personajesonic.cpp \
    src/obstaculopendulo.cpp \
    src/itemrecolectable.cpp \
    src/torretelegrafo.cpp \
    src/proyectilmortero.cpp \
    src/agenteartillero.cpp \
    src/motornivel.cpp \
    src/lienzojuego.cpp \
    src/gestoraudio.cpp \
    src/ventanaprincipal.cpp

HEADERS += \
    include/entidadfisica.h \
    include/excepcionjuego.h \
    include/personajesonic.h \
    include/obstaculopendulo.h \
    include/itemrecolectable.h \
    include/torretelegrafo.h \
    include/proyectilmortero.h \
    include/agenteartillero.h \
    include/motornivel.h \
    include/lienzojuego.h \
    include/gestoraudio.h \
    include/ventanaprincipal.h
