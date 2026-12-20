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

# App icons -> /usr/share/icons/hicolor/<size>/apps (matches rpm yaml Files list)
icon86.files = icons/86x86/$${TARGET}.png
icon86.path = $[QT_INSTALL_PREFIX]/../share/icons/hicolor/86x86/apps
icon108.files = icons/108x108/$${TARGET}.png
icon108.path = $[QT_INSTALL_PREFIX]/../share/icons/hicolor/108x108/apps
icon128.files = icons/128x128/$${TARGET}.png
icon128.path = $[QT_INSTALL_PREFIX]/../share/icons/hicolor/128x128/apps
INSTALLS += icon86 icon108 icon128

DISTFILES += \
    tests/tests.pro \
    tests/tst_notestore.cpp
