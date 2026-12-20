QT += core gui widgets
CONFIG += c++17

TARGET = ExprCalculator
TEMPLATE = app

SOURCES += \
    main.cpp \
    MainWindow.cpp \
    Calculator.cpp \
    ExprTree.cpp \
    HistoryFile.cpp

HEADERS += \
    MainWindow.h \
    Calculator.h \
    ExprTree.h \
    LLStack.h \
    HistoryFile.h

RESOURCES += resources.qrc

# history.bin is saved in the project folder
DEFINES += HISTORY_DIR=\\\"$$PWD\\\"
