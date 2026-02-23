QT       += core gui sql

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    admin_win.cpp \
    filtr_class.cpp \
    for_employees.cpp \
    info_class.cpp \
    main.cpp \
    mainwindow.cpp \
    registration_wind.cpp \
    set_style_for_widget.cpp \
    work_db.cpp \
    work_file.cpp

HEADERS += \
    admin_win.h \
    filtr_class.h \
    for_employees.h \
    info_class.h \
    mainwindow.h \
    registration_wind.h \
    set_style_for_widget.h \
    work_db.h \
    work_file.h

FORMS += \
    admin_win.ui \
    for_employees.ui \
    mainwindow.ui \
    registration_wind.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
