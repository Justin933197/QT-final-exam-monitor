QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    choosewindow.cpp \
    customgame.cpp \
    customsetupdialog.cpp \
    easygame.cpp \
    gamestyle.cpp \
    hardgame.cpp \
    main.cpp \
    mainwindow.cpp \
    mediumgame.cpp \
    presetgamefeatures.cpp

HEADERS += \
    choosewindow.h \
    customgame.h \
    customsetupdialog.h \
    customtypes.h \
    easygame.h \
    gamestyle.h \
    hardgame.h \
    mainwindow.h \
    mediumgame.h \
    presetgamefeatures.h

FORMS += \
    choosewindow.ui \
    easygame.ui \
    hardgame.ui \
    mainwindow.ui \
    mediumgame.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
