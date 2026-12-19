TEMPLATE = app
TARGET = SideB
QT += core gui widgets sql

SOURCES += \
    albumcard.cpp \
    albumdata.cpp \
    albumdetailspage.cpp \
    database.cpp \
    favoritepage.cpp \
    main.cpp \
    searchresultspage.cpp \
    settingswindow.cpp \
    sideb.cpp \
    toggleswitch.cpp

HEADERS += \
    album.h \
    albumcard.h \
    albumdata.h \
    albumdetailspage.h \
    database.h \
    favoritepage.h \
    searchresultspage.h \
    settingswindow.h \
    sideb.h \
    theme.h \
    toggleswitch.h

RESOURCES += \
    image.qrc
