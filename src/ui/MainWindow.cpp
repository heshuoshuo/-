#include "MainWindow.h"
#include "DigitalHuman.h"
#include "SidebarWidget.h"
#include "ChatWidget.h"
#include "AvatarWidget.h"
#include "MusicPlayerWidget.h"
#include "WeatherWidget.h"
#include "SettingsWidget.h"
#include "ControlWidget.h"
#include "AppConfig.h"
#include "Logger.h"
#include "AnimationManager.h"
#include "AnimationState.h"
#include "MusicTrack.h"
#include "WeatherData.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QSplitter>
#include <QCloseEvent>
#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUi();
    setupConnections();
    loadSettings();

    Logger::instance()->info("MainWindow", "主窗口初始化完成");
}

MainWindow::~MainWindow()
{
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    // 保存窗口大小
    AppConfig::instance()->setWindowSize(width(), height());
    AppConfig::instance()->setLastActiveTab(m_stackedWidget->currentIndex());
    AppConfig::instance()->save();

    event->accept();
}

void MainWindow::onPageSelected(int index)
{
    m_stackedWidget->setCurrentIndex(index);
}

void MainWindow::onSettingsChanged()
{
    // 设置变更后重新加载配置
    m_digitalHuman->reloadConfig();
}

void MainWindow::setupUi()
{
    setWindowTitle("数字人助手");
    setMinimumSize(1024, 768);

    // 中央组件
    QWidget *centralWidget = new QWidget(this);
    QHBoxLayout *mainLayout = new QHBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // 侧边导航栏
    m_sidebar = new SidebarWidget(centralWidget);
    mainLayout->addWidget(m_sidebar);

    // 堆叠页面
    m_stackedWidget = new QStackedWidget(centralWidget);

    // 页面0：聊天页面（数字人 + 聊天）
    QWidget *chatPage = new QWidget();
    QHBoxLayout *chatLayout = new QHBoxLayout(chatPage);
    chatLayout->setContentsMargins(0, 0, 0, 0);

    QSplitter *splitter = new QSplitter(Qt::Horizontal, chatPage);

    // 左侧：数字人形象 + 控制栏
    QWidget *avatarArea = new QWidget();
    QVBoxLayout *avatarLayout = new QVBoxLayout(avatarArea);
    avatarLayout->setContentsMargins(10, 10, 10, 10);

    m_avatarWidget = new AvatarWidget(avatarArea);
    avatarLayout->addWidget(m_avatarWidget);

    m_controlWidget = new ControlWidget(avatarArea);
    avatarLayout->addWidget(m_controlWidget);

    // 右侧：聊天区域
    m_chatWidget = new ChatWidget();

    splitter->addWidget(avatarArea);
    splitter->addWidget(m_chatWidget);
    splitter->setSizes({400, 600});

    chatLayout->addWidget(splitter);
    m_stackedWidget->addWidget(chatPage);

    // 页面1：音乐播放
    m_musicWidget = new MusicPlayerWidget();
    m_stackedWidget->addWidget(m_musicWidget);

    // 页面2：天气查询
    m_weatherWidget = new WeatherWidget();
    m_stackedWidget->addWidget(m_weatherWidget);

    // 页面3：设置
    m_settingsWidget = new SettingsWidget();
    m_stackedWidget->addWidget(m_settingsWidget);

    mainLayout->addWidget(m_stackedWidget);

    setCentralWidget(centralWidget);

    // 状态栏
    m_statusLabel = new QLabel("就绪");
    statusBar()->addWidget(m_statusLabel);

    // 创建数字人核心（非UI，但协调所有功能）
    m_digitalHuman = new DigitalHuman(this);
}

void MainWindow::setupConnections()
{
    // 侧边栏导航
    connect(m_sidebar, &SidebarWidget::pageSelected,
            this, &MainWindow::onPageSelected);

    // 聊天消息发送
    connect(m_chatWidget, &ChatWidget::messageSent,
            m_digitalHuman, &DigitalHuman::onUserMessage);

    // 语音输入
    connect(m_chatWidget, &ChatWidget::startListeningRequested,
            m_digitalHuman, &DigitalHuman::onStartListening);
    connect(m_chatWidget, &ChatWidget::stopListeningRequested,
            m_digitalHuman, &DigitalHuman::onStopListening);
    connect(m_digitalHuman, &DigitalHuman::speechRecognized,
            m_chatWidget, &ChatWidget::onSpeechRecognized);
    connect(m_digitalHuman, &DigitalHuman::listeningStateChanged,
            m_chatWidget, &ChatWidget::onListeningStateChanged);

    // AI回复显示
    connect(m_digitalHuman, &DigitalHuman::replyReady,
            m_chatWidget, [this](const QString &reply) {
        m_chatWidget->addMessage(reply, ChatWidget::MessageType::AI);
    });

    // 错误显示
    connect(m_digitalHuman, &DigitalHuman::errorOccurred,
            m_chatWidget, [this](const QString &error) {
        m_chatWidget->addSystemMessage("错误: " + error);
        m_controlWidget->setListening(false);
    });

    // 动画状态变化
    connect(m_digitalHuman, &DigitalHuman::animationStateChanged,
            this, [this](Animation::State state) {
        m_statusLabel->setText(Animation::stateName(state));
    });

    // 动画播放（GIF）
    connect(m_digitalHuman->animationManager(), &AnimationManager::animationReady,
            m_avatarWidget, [this](QMovie *movie) {
        if (movie) {
            m_avatarWidget->setAnimation(movie);
        }
    });

    // 静态图片播放（PNG）
    connect(m_digitalHuman->animationManager(), &AnimationManager::staticImageReady,
            m_avatarWidget, [this](const QPixmap &pixmap) {
        m_avatarWidget->setStaticImage(pixmap);
    });

    // 控制栏
    connect(m_controlWidget, &ControlWidget::clearHistoryRequested, this, [this]() {
        m_digitalHuman->clearHistory();
        m_chatWidget->clearMessages();
        m_chatWidget->addSystemMessage("聊天记录已清空");
    });

    connect(m_controlWidget, &ControlWidget::newConversationRequested, this, [this]() {
        m_digitalHuman->clearHistory();
        m_chatWidget->clearMessages();
        m_chatWidget->addSystemMessage("新对话已开始");
    });

    connect(m_controlWidget, &ControlWidget::speechToggled,
            m_digitalHuman, &DigitalHuman::setSpeechEnabled);
    connect(m_controlWidget, &ControlWidget::listeningToggled,
            this, [this](bool listening) {
        if (listening) {
            m_digitalHuman->onStartListening();
        } else {
            m_digitalHuman->onStopListening();
        }
    });
    connect(m_digitalHuman, &DigitalHuman::listeningStateChanged,
            m_controlWidget, &ControlWidget::setListening);

    // 音乐播放界面
    connect(m_musicWidget, &MusicPlayerWidget::searchRequested,
            m_digitalHuman, &DigitalHuman::onMusicSearchRequested);
    connect(m_musicWidget, &MusicPlayerWidget::playRequested,
            m_digitalHuman, &DigitalHuman::onMusicPlayRequested);
    connect(m_musicWidget, &MusicPlayerWidget::pauseRequested,
            m_digitalHuman, &DigitalHuman::onMusicPause);
    connect(m_musicWidget, &MusicPlayerWidget::resumeRequested,
            m_digitalHuman, &DigitalHuman::onMusicResume);
    connect(m_musicWidget, &MusicPlayerWidget::nextRequested,
            m_digitalHuman, &DigitalHuman::onMusicNext);
    connect(m_musicWidget, &MusicPlayerWidget::prevRequested,
            m_digitalHuman, &DigitalHuman::onMusicPrev);
    connect(m_musicWidget, &MusicPlayerWidget::volumeChanged,
            m_digitalHuman, &DigitalHuman::onMusicVolumeChanged);

    connect(m_digitalHuman, &DigitalHuman::musicSearchResultsReady,
            m_musicWidget, &MusicPlayerWidget::showSearchResults);
    connect(m_digitalHuman, &DigitalHuman::musicPlaybackStateChanged,
            m_musicWidget, &MusicPlayerWidget::updatePlaybackState);
    connect(m_digitalHuman, &DigitalHuman::currentTrackChanged,
            m_musicWidget, &MusicPlayerWidget::updateCurrentTrack);

    // 天气查询界面
    connect(m_weatherWidget, &WeatherWidget::weatherRequested,
            m_digitalHuman, &DigitalHuman::onWeatherRequested);
    connect(m_weatherWidget, &WeatherWidget::refreshRequested,
            m_digitalHuman, &DigitalHuman::onWeatherRefresh);

    connect(m_digitalHuman, &DigitalHuman::currentWeatherReady,
            m_weatherWidget, &WeatherWidget::updateCurrentWeather);
    connect(m_digitalHuman, &DigitalHuman::hourlyForecastReady,
            m_weatherWidget, &WeatherWidget::updateHourlyForecast);
    connect(m_digitalHuman, &DigitalHuman::dailyForecastReady,
            m_weatherWidget, &WeatherWidget::updateDailyForecast);
    connect(m_digitalHuman, &DigitalHuman::weatherAlertsReady,
            m_weatherWidget, &WeatherWidget::updateAlerts);
    connect(m_digitalHuman, &DigitalHuman::minutelyPrecipReady,
            m_weatherWidget, &WeatherWidget::updateMinutelyPrecip);
    connect(m_digitalHuman, &DigitalHuman::airQualityReady,
            m_weatherWidget, &WeatherWidget::updateAirQuality);

    // 设置变更
    connect(m_settingsWidget, &SettingsWidget::settingsChanged,
            this, &MainWindow::onSettingsChanged);

    // 触发初始待机动画
    m_avatarWidget->setAnimation(m_digitalHuman->animationManager()->currentMovie());
}

void MainWindow::loadSettings()
{
    AppConfig *config = AppConfig::instance();
    resize(config->windowWidth(), config->windowHeight());
    m_stackedWidget->setCurrentIndex(config->lastActiveTab());
    m_sidebar->setActivePage(config->lastActiveTab());
}
