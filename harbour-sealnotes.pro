TARGET = harbour-sealnotes

CONFIG += sailfishapp
CONFIG += c++11

QT += core gui qml quick

SOURCES += \
    src/main.cpp \
    src/notestore.cpp \
    src/notemodel.cpp \
    src/tagmodel.cpp \
    src/markdownparser.cpp

HEADERS += \
    src/notestore.h \
    src/notemodel.h \
    src/tagmodel.h \
    src/markdownparser.h

OTHER_FILES += \
    qml/harbour-sealnotes.qml \
    qml/cover/CoverPage.qml \
    qml/pages/NotesListPage.qml \
    qml/pages/NoteEditPage.qml \
    qml/pages/NotePreviewPage.qml \
    qml/pages/TagSidebarPage.qml \
    qml/pages/SettingsPage.qml \
    qml/pages/TrashPage.qml \
    harbour-sealnotes.desktop \
    rpm/harbour-sealnotes.spec \
    rpm/harbour-sealnotes.yaml \
    README.md \
    ARCHITECTURE.md

DISTFILES += \
    tests/tests.pro \
    tests/tst_notestore.cpp
