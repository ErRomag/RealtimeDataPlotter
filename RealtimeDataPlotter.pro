QT       += core gui network printsupport

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

DEFINES += QT_DEPRECATED_WARNINGS

SOURCES += \
    Connections/TcpClient.cpp \
    Connections/UdpConnection.cpp \
    QCustomplot/qcustomplot.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    Connections/TcpClient.h \
    Connections/UdpConnection.h \
    QCustomplot/qcustomplot.h \
    Structs/OscilloscopeStruct.h \
    mainwindow.h

qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

FORMS += \
    mainwindow.ui
