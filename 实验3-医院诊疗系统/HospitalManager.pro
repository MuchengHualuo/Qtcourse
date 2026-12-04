QT       += core gui widgets sql

CONFIG   += c++17
TEMPLATE  = app
TARGET    = HospitalManager

INCLUDEPATH += $$PWD/src

SOURCES += \
    src/main.cpp \
    src/db/DatabaseManager.cpp \
    src/ui/LoginDialog.cpp \
    src/ui/MainWindow.cpp \
    src/ui/HomePage.cpp \
    src/ui/PatientPage.cpp \
    src/ui/PatientDialog.cpp \
    src/ui/DoctorPage.cpp \
    src/ui/HistoryPage.cpp \
    src/ui/Delegates.cpp

HEADERS += \
    src/db/DatabaseManager.h \
    src/ui/LoginDialog.h \
    src/ui/MainWindow.h \
    src/ui/HomePage.h \
    src/ui/PatientPage.h \
    src/ui/PatientDialog.h \
    src/ui/DoctorPage.h \
    src/ui/HistoryPage.h \
    src/ui/Delegates.h

# 可执行文件输出到 bin 目录；编译后把 config/db.ini 复制到 bin 下（见 README 的说明）
DESTDIR = $$PWD/bin
