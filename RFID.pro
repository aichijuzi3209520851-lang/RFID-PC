QT       += core gui multimedia multimediawidgets

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++14

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    titlebar.cpp \
    sidebar.cpp \
    pagerealtime.cpp \
    pagerecord.cpp \
    pageemployee.cpp \
    pagestats.cpp \
    mockdata.cpp \
    chartwidget.cpp \
    cameradialog.cpp

HEADERS += \
    mainwindow.h \
    titlebar.h \
    sidebar.h \
    pagerealtime.h \
    pagerecord.h \
    pageemployee.h \
    pagestats.h \
    mockdata.h \
    chartwidget.h \
    cameradialog.h

RESOURCES += \
    res.qrc

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
