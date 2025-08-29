QT += core network sql
CONFIG += c++17 console
TEMPLATE = app

SOURCES += \
    main.cpp \
    server.cpp \
    connection.cpp

HEADERS += \
    server.h \
    connection.h
