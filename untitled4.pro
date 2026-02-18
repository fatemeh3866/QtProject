QT       += core gui network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    app_session.cpp \
    connect4.cpp \
    connect4_dialog.cpp \
    connect4_server.cpp \
    crypto_utils.cpp \
    edit_profile_dialog.cpp \
    forgot.cpp \
    game_home_dialog.cpp \
    history_store.cpp \
    json_line_socket.cpp \
    login.cpp \
    main.cpp \
    mainwindow.cpp \
    othello.cpp \
    othello_dialog.cpp \
    othello_server.cpp \
    profile_store.cpp \
    sign.cpp \
    start_game_dialog.cpp \
    ui_hook.cpp \
    user.cpp \
    user_store.cpp \
    users.cpp \
    welcome.cpp

HEADERS += \
    app_session.h \
    connect4.h \
    connect4_dialog.h \
    connect4_server.h \
    crypto_utils.h \
    edit_profile_dialog.h \
    forgot.h \
    game_home_dialog.h \
    history_store.h \
    host_config.h \
    json_line_socket.h \
    login.h \
    mainwindow.h \
    othello.h \
    othello_dialog.h \
    othello_server.h \
    profile_store.h \
    sign.h \
    start_game_dialog.h \
    ui_hook.h \
    user.h \
    user_store.h \
    users.h \
    welcome.h

FORMS += \
    forgot.ui \
    login.ui \
    mainwindow.ui \
    sign.ui \
    welcome.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
