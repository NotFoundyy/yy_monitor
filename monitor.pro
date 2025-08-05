#-------------------------------------------------
#
# Project created by QtCreator 2024-12-16T15:29:27
#
#-------------------------------------------------

QT       += core gui
QT       += core gui multimedia multimediawidgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = monitor
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

CONFIG += c++11
QT += core gui sql

SOURCES += \
        main.cpp \
#        mainwidget.cpp
    view/mainwidget.cpp \
    control/mycontroller.cpp \
    model/singletondb.cpp \
    model/usermodel.cpp \
    view/startview.cpp \
    control/startitem.cpp \
    view/settingview.cpp \
    control/settingcontroller.cpp \
    model/settingmodel.cpp \
    view/loginwidget.cpp \
    view/registerwidget.cpp \
    control/maincontroller.cpp \
    model/mainmodel.cpp \
    model/decodetoh264.cpp \
    model/decodetorgb32.cpp \
    thread/playthread.cpp \
    view/playwidget.cpp \
    thread/camerathread.cpp \
    view/camerawidget.cpp \
    view/playbackwidget.cpp \
    model/decodetoyuv420p.cpp \
    model/encodetoh264.cpp \
    model/trancecode.cpp \
    thread/videothread.cpp

HEADERS += \
#        mainwidget.h
    view/mainwidget.h \
    control/mycontroller.h \
    model/singletondb.h \
    model/usermodel.h \
    view/startview.h \
    control/startitem.h \
    view/settingview.h \
    control/settingcontroller.h \
    model/settingmodel.h \
    view/loginwidget.h \
    view/registerwidget.h \
    control/maincontroller.h \
    model/mainmodel.h \
    model/decodetoh264.h \
    model/decodetorgb32.h \
    thread/playthread.h \
    view/playwidget.h \
    thread/camerathread.h \
    view/camerawidget.h \
    view/playbackwidget.h \
    model/decodetoyuv420p.h \
    model/encodetoh264.h \
    model/trancecode.h \
    thread/videothread.h

LIBS += $$PWD/lib/sqlite3.lib
DESTDIR = bin
INCLUDEPATH += ./ffmpeglib/include

LIBS += $$PWD/ffmpeglib/lib/avcodec.lib  \
        $$PWD/ffmpeglib/lib/avdevice.lib  \
        $$PWD/ffmpeglib/lib/avfilter.lib  \
        $$PWD/ffmpeglib/lib/avformat.lib  \
        $$PWD/ffmpeglib/lib/avutil.lib  \
        $$PWD/ffmpeglib/lib/swresample.lib  \
        $$PWD/ffmpeglib/lib/swscale.lib

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resourse.qrc
