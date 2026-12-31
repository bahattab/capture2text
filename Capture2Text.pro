
QT += core

# Needed by ONNX Runtime
CONFIG += c++17

!console {
    QT += gui network texttospeech
    greaterThan(QT_MAJOR_VERSION, 4): QT += widgets
}

TARGET = Capture2Text

console {
    TARGET = Capture2Text_CLI
}

TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which as been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# Disable warning: C4305: 'initializing': truncation from 'double' to 'l_float32'
QMAKE_CXXFLAGS += /wd4305

# Disable warning: C4099: 'ETEXT_DESC': type name first seen using 'class' now seen using 'struct'
QMAKE_CXXFLAGS += /wd4099

console {
    DEFINES += CLI_BUILD
}

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += main.cpp\
    Furigana.cpp \
    BoundingTextRect.cpp \
    RunGuard.cpp \
    CommandLine.cpp \
    UtilsLang.cpp \
    UtilsImg.cpp \
    PostProcess.cpp \
    PreProcess.cpp \
    OcrEngine.cpp \
    LangDetector.cpp \
    UtilsCommon.cpp


HEADERS  += \
    Furigana.h \
    BoundingTextRect.h \
    CommandLine.h \
    UtilsLang.h \
    UtilsImg.h \
    PostProcess.h \
    PreProcess.h \
    PreProcessCommon.h \
    OcrEngine.h \
    LangDetector.h \
    UtilsCommon.h

!console {
    SOURCES += \
        AiClient.cpp \
        AiPreset.cpp \
        AiVoice.cpp \
        AiPresetDialog.cpp \
        AiSettingsWidget.cpp \
        MainWindow.cpp \
        SettingsDialog.cpp \
        Settings.cpp \
        PopupDialog.cpp \
        Preview.cpp \
        SampleBox.cpp \
        Translate.cpp \
        Hotkey.cpp \
        HotkeyWidget.cpp \
        CaptureBox.cpp \
        AboutDialog.cpp \
        WelcomeDialog.cpp \
        KeyboardHook.cpp \
        MouseHook.cpp \
        Speech.cpp

    HEADERS  += \
        AiClient.h \
        AiPreset.h \
        AiVoice.h \
        AiPresetDialog.h \
        AiSettingsWidget.h \
        MainWindow.h \
        RunGuard.h \
        SettingsDialog.h \
        Preview.h \
        Settings.h \
        PopupDialog.h \
        SampleBox.h \
        Translate.h \
        Hotkey.h \
        HotkeyWidget.h \
        CaptureBox.h \
        AboutDialog.h \
        ReplyTimeout.h \
        WelcomeDialog.h \
        KeyboardHook.h \
        MouseHook.h \
        Speech.h

    FORMS    += \
        AiPresetDialog.ui \
        AiSettingsWidget.ui \
        SettingsDialog.ui \
        PopupDialog.ui \
        HotkeyWidget.ui \
        AboutDialog.ui \
        WelcomeDialog.ui
}

# To use your own Tesseract and Leptonica, pass both variables to qmake, for example:
#   qmake "DEPS_INCLUDEPATH=C:/deps/include/tesseract C:/deps/include/leptonica"
#         "DEPS_LIBS=C:/deps/lib/tesseract40.lib C:/deps/lib/leptonica-1.74.4.lib"
# Otherwise the original paths below are used.
!isEmpty(DEPS_LIBS) {
    INCLUDEPATH += $$DEPS_INCLUDEPATH
    LIBS += $$DEPS_LIBS
} else {
    INCLUDEPATH += E:\Dev\cpp\Tess4\tesseract\api
    INCLUDEPATH += E:\Dev\cpp\Tess4\tesseract\ccmain
    INCLUDEPATH += E:\Dev\cpp\Tess4\tesseract\ccstruct
    INCLUDEPATH += E:\Dev\cpp\Tess4\tesseract\ccutil
    INCLUDEPATH += E:\Dev\cpp\Leptonica_1.74.4\src

    # Tesseract and Leptonica
    bits32 {
        # 32-bit
        win32:CONFIG(release, debug|release): LIBS += -LE:\Dev\cpp\Leptonica_1.74.4\bin\32\Release \
            -LE:\Dev\cpp\Tess4\tesseract\build\Release \
            -ltesseract400
        else:win32:CONFIG(debug, debug|release): LIBS += -LE:\Dev\cpp\Leptonica_1.74.4\bin\32\Debug \
            -LE:\Dev\cpp\Tess4\tesseract\build\Debug \
            -ltesseract400d

    } else {
        # 64-bit
        win32:CONFIG(release, debug|release): LIBS += -LE:\Dev\cpp\Leptonica_1.74.4\bin\64\Release \
            -LE:\Dev\cpp\Tess4\tesseract\win64\Release \
            -ltesseract400
        else:win32:CONFIG(debug, debug|release): LIBS += -LE:\Dev\cpp\Leptonica_1.74.4\bin\64\Debug \
            -LE:\Dev\cpp\Tess4\tesseract\win64\Debug \
            -ltesseract400d
    }


    LIBS += -lpvt.cppan.demo.danbloomberg.leptonica-1.74.4
}

LIBS += -luser32

# Language detection of Windows
LIBS += -lelscore

# Used to encrypt the AI API keys, and to play the AI voices
!console: LIBS += -lcrypt32 -lwinmm

# Headers of ONNX Runtime, for the AI voices. Pass the path to qmake, for example "ONNX_INCLUDEPATH=C:/deps/include/onnxruntime"
!console: INCLUDEPATH += $$ONNX_INCLUDEPATH

!console {
    RESOURCES += \
        resource.qrc
}

# Needed for the icon
RC_FILE = Capture2Text.rc
