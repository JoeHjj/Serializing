# Define the project
QT       += core
QT       -= gui

CONFIG   += c++17 console
CONFIG   -= app_bundle

# Define the project name and target
TARGET = SerializationExample
TEMPLATE = app

CONFIG += link_pkgconfig
PKGCONFIG += nlohmann_json pugixml

# Base project directory
BASE_DIR = $$PWD

# Define the source files (with full path)
SOURCES += $$BASE_DIR/main.cpp \
           $$BASE_DIR/JSONDeserializer.cpp \
           $$BASE_DIR/JSONSerializer.cpp \
           $$BASE_DIR/XmlDeserializer.cpp \
           $$BASE_DIR/SerializerManager.cpp \
           $$BASE_DIR/DeserializerManager.cpp

# Define the header files (with full path)
HEADERS += $$BASE_DIR/ISerializer.h \
           $$BASE_DIR/SerializerEncryptionDecorator.h \
           $$BASE_DIR/DeserializerEncryptionDecorator.h \
           $$BASE_DIR/IDeserializer.h \
           $$BASE_DIR/SerializationFormat.h \
           $$BASE_DIR/JSONSerializer.h \
           $$BASE_DIR/JSONDeserializer.h \
           $$BASE_DIR/XMLSerializer.h \
           $$BASE_DIR/XMLDeserializer.h \
           $$BASE_DIR/CSVSerializer.h \
           $$BASE_DIR/CSVDeserializer.h \
           $$BASE_DIR/CustomSerializer.h \
           $$BASE_DIR/CustomDeserializer.h \
           $$BASE_DIR/SerializerFactory.h \
           $$BASE_DIR/DeserializerFactory.h \
           $$BASE_DIR/SerializerManager.h \
           $$BASE_DIR/DeserializerManager.h \
           $$BASE_DIR/ErrorHandler.h \
           $$BASE_DIR/ConsoleErrorHandler.h

# Custom output directories for build artifacts
OBJECTS_DIR = $$OUT_PWD/build/obj
MOC_DIR     = $$OUT_PWD/build/moc
UI_DIR      = $$OUT_PWD/build/ui
RCC_DIR     = $$OUT_PWD/build/rcc

debug {
    DESTDIR      = $$OUT_PWD/build/debug/bin
    OBJECTS_DIR  = $$OUT_PWD/build/debug/obj
    MOC_DIR      = $$OUT_PWD/build/debug/moc
    UI_DIR       = $$OUT_PWD/build/debug/ui
    RCC_DIR      = $$OUT_PWD/build/debug/rcc
}

release {
    DESTDIR      = $$OUT_PWD/build/release/bin
    OBJECTS_DIR  = $$OUT_PWD/build/release/obj
    MOC_DIR      = $$OUT_PWD/build/release/moc
    UI_DIR       = $$OUT_PWD/build/release/ui
    RCC_DIR      = $$OUT_PWD/build/release/rcc
}

# Include project directory for headers
INCLUDEPATH += $$BASE_DIR

# Add other necessary Qt modules if needed
# QT += network
