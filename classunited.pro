QT       += core gui widgets network multimedia

TARGET = classunited
TEMPLATE = app
CONFIG += c++17

# 头文件
HEADERS += \
    src/core/DigitalHuman.h \
    src/core/AppConfig.h \
    src/core/ChatHistory.h \
    src/core/MessageParser.h \
    src/core/FunctionCallHandler.h \
    src/ai/AIClient.h \
    src/ai/OpenAICompatibleClient.h \
    src/ai/DeepSeekClient.h \
    src/ai/AIClientFactory.h \
    src/speech/TTSProvider.h \
    src/speech/HttpTTSProvider.h \
    src/speech/SuolTTSProvider.h \
    src/speech/TTSProviderFactory.h \
    src/speech/STTService.h \
    src/speech/HttpSTTService.h \
    src/speech/BaiduSTTService.h \
    src/speech/STTServiceFactory.h \
    src/animation/AnimationState.h \
    src/animation/AnimationManager.h \
    src/animation/AvatarWidget.h \
    src/animation/GifResourceCache.h \
    src/ui/MainWindow.h \
    src/ui/ChatWidget.h \
    src/ui/SidebarWidget.h \
    src/ui/ControlWidget.h \
    src/ui/MusicPlayerWidget.h \
    src/ui/WeatherWidget.h \
    src/ui/SettingsWidget.h \
    src/ui/StyleManager.h \
    src/music/MusicService.h \
    src/music/HttpMusicService.h \
    src/music/NeteaseMusicService.h \
    src/music/SuolMusicService.h \
    src/music/MusicPlayer.h \
    src/music/MusicTrack.h \
    src/music/MusicServiceFactory.h \
    src/weather/WeatherService.h \
    src/weather/HttpWeatherService.h \
    src/weather/QWeatherService.h \
    src/weather/WeatherData.h \
    src/weather/GeoLocation.h \
    src/weather/WeatherServiceFactory.h \
    src/utils/NetworkHelper.h \
    src/utils/Logger.h

# 源文件
SOURCES += \
    src/main.cpp \
    src/core/DigitalHuman.cpp \
    src/core/AppConfig.cpp \
    src/core/ChatHistory.cpp \
    src/core/MessageParser.cpp \
    src/core/FunctionCallHandler.cpp \
    src/ai/AIClient.cpp \
    src/ai/OpenAICompatibleClient.cpp \
    src/ai/DeepSeekClient.cpp \
    src/ai/AIClientFactory.cpp \
    src/speech/HttpTTSProvider.cpp \
    src/speech/SuolTTSProvider.cpp \
    src/speech/TTSProviderFactory.cpp \
    src/speech/HttpSTTService.cpp \
    src/speech/BaiduSTTService.cpp \
    src/speech/STTServiceFactory.cpp \
    src/animation/AnimationManager.cpp \
    src/animation/AvatarWidget.cpp \
    src/animation/GifResourceCache.cpp \
    src/ui/MainWindow.cpp \
    src/ui/ChatWidget.cpp \
    src/ui/SidebarWidget.cpp \
    src/ui/ControlWidget.cpp \
    src/ui/MusicPlayerWidget.cpp \
    src/ui/WeatherWidget.cpp \
    src/ui/SettingsWidget.cpp \
    src/ui/StyleManager.cpp \
    src/music/HttpMusicService.cpp \
    src/music/NeteaseMusicService.cpp \
    src/music/SuolMusicService.cpp \
    src/music/MusicPlayer.cpp \
    src/music/MusicTrack.cpp \
    src/music/MusicServiceFactory.cpp \
    src/weather/HttpWeatherService.cpp \
    src/weather/QWeatherService.cpp \
    src/weather/WeatherData.cpp \
    src/weather/GeoLocation.cpp \
    src/weather/WeatherServiceFactory.cpp \
    src/utils/NetworkHelper.cpp \
    src/utils/Logger.cpp

# UI文件
FORMS += \
    src/ui/MainWindow.ui

# 资源文件
RESOURCES += \
    resources/resources.qrc

# 头文件搜索路径
INCLUDEPATH += src/core \
               src/ai \
               src/speech \
               src/animation \
               src/ui \
               src/music \
               src/weather \
               src/utils
