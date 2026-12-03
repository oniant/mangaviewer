#-------------------------------------------------
#
# Project created by QtCreator 2012-08-07T09:58:37
#
#-------------------------------------------------

QT       += core gui xml
QT += widgets

TARGET =mangaviewer 
TEMPLATE = app


SOURCES += filemanager.cpp \
    main.cpp \
    msgpainter.cpp \
    viewercommand.cpp \
    commandregistry.cpp \
    keymapper.cpp \
    qgraphicsmanagaview.cpp \
    localfolderloader.cpp \
    zipfileloader.cpp \
    qgraphicsgridscrollitem.cpp \
    pagemanager.cpp \
    qgraphicssimplebackgroundtextitem.cpp \
 #   settingsdialog.cpp \
    shortcutmanager.cpp \
    gotodialog.cpp \
    common.cpp


HEADERS  +=    filemanager.h \
    msgpainter.h \
    viewercommand.h \
    commandregistry.h \
    keymapper.h \
    qgraphicsmanagaview.h \
    common.h \
    folderloader.h \
    localfolderloader.h \
    zipfileloader.h \
    qgraphicsgridscrollitem.h \
    pagemanager.h \
    qgraphicssimplebackgroundtextitem.h \
   # settingsdialog.h \
    shortcutmanager.h \
    gotodialog.h \
    unarr\unarr.h

FORMS    +=  qgraphicsmanagaview.ui \
    gotodialog.ui
   # settingsdialog.ui

# LIBS += $$PWD/lib/libarchive_static.a \
#         $$PWD/lib/libzlibstatic.a \
#         $$PWD/lib/libbz2.a \
#         $$PWD/lib/liblzma.a \
#         -lbcrypt

# 额外参数QMAKE_CXXFLAGS_RELEASE="-O1 -Gy -Gw -GL -MD" \
# QMAKE_LFLAGS_RELEASE="/NOLOGO /DYNAMICBASE /NXCOMPAT /LTCG \
# /OPT:REF /OPT:ICF=5 /MANIFEST:EMBED /INCREMENTAL:NO /NODEFAULTLIB:libcmt.lib"

DEFINES += LZMA_API_STATIC
LIBS += $$PWD/lib/unarr.lib \
        $$PWD/lib/libbz2.lib \
        $$PWD/lib/lzma.lib \
        $$PWD/lib/zlibstatic.lib \
        -lbcrypt

INCLUDEPATH+= ./include

include(qhotkey.pri)

RESOURCES += \
    resources.qrc

APP_QML_FILES.files = resources/readme.html resources/settings.ini resources/shortcuts.xml
APP_QML_FILES.path = Contents/MacOS
QMAKE_BUNDLE_DATA += APP_QML_FILES

RC_ICONS = images/logo.ico
