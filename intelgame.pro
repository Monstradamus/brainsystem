#-------------------------------------------------
#
# Project created by QtCreator 2017-03-05T16:19:45
#
#-------------------------------------------------

QT       += core gui serialport multimedia

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = intelgame
TEMPLATE = app

CONFIG += c++11


SOURCES += main.cpp\
        mainwindow.cpp \
    settingsdialog.cpp \
    digitalclock.cpp

HEADERS  += mainwindow.h \
    settingsdialog.h \
    digitalclock.h

FORMS    += mainwindow.ui \
    settingsdialog.ui

RESOURCES += \
    picture.qrc
