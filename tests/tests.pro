QT += testlib core gui widgets network multimedia
CONFIG += c++17 console
CONFIG -= app_bundle
TEMPLATE = app
TARGET = tests

# 包含路径
INCLUDEPATH += $$PWD/../src/core \
               $$PWD/../src/ai \
               $$PWD/../src/animation \
               $$PWD/../src/music \
               $$PWD/../src/weather \
               $$PWD/../src/utils \
               $$PWD/../src/ui

# 包含所有源文件（测试需要链接被测代码）
include(../src/core/core.pri)
include(../src/ai/ai.pri)
include(../src/animation/animation.pri)
include(../src/music/music.pri)
include(../src/weather/weather.pri)
include(../src/utils/utils.pri)

# 测试源文件
SOURCES += \
    main.cpp \
    TestMessageParser.cpp \
    TestChatHistory.cpp \
    TestAnimationManager.cpp

HEADERS += \
    TestMessageParser.h \
    TestChatHistory.h \
    TestAnimationManager.h
