TARGET = tst_notestore
CONFIG += console testcase c++11
CONFIG -= app_bundle
QT += core testlib
QT -= gui

INCLUDEPATH += ../src

SOURCES += \
    tst_notestore.cpp \
    ../src/notestore.cpp \
    ../src/markdownparser.cpp

HEADERS += \
    ../src/notestore.h \
    ../src/markdownparser.h
