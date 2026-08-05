QT       += core widgets gui

TARGET = KLineProject
TEMPLATE = app

CONFIG += c++11

# 添加 Qt 头文件路径（如果自动找不到）
INCLUDEPATH += C:/Qt/6.11.1/mingw_64/include
INCLUDEPATH += C:/Qt/6.11.1/mingw_64/include/QtWidgets
INCLUDEPATH += C:/Qt/6.11.1/mingw_64/include/QtGui
INCLUDEPATH += C:/Qt/6.11.1/mingw_64/include/QtCore

SOURCES += \
    kline_core.cpp \
    basic_array.cpp \
    file_reader.cpp \
    record_array.cpp \
    kline_widget.cpp \
    main.cpp

HEADERS += \
    kline_core.h \
    basic_array.h \
    file_reader.h \
    record_array.h \
    kline_widget.h

DESTDIR = ./bin
win32-msvc* {
    # MSVC 编译器
    QMAKE_CXXFLAGS += /utf-8
    QMAKE_CXXFLAGS += /Zc:__cplusplus
}

win32-g++ {
    # MinGW 编译器
    QMAKE_CXXFLAGS += -fexec-charset=UTF-8 -finput-charset=UTF-8
}
QT += core widgets network


