#include "AppConfig.h"
#include "Logger.h"
#include <QStandardPaths>
#include <QDir>

AppConfig* AppConfig::s_instance = nullptr;

AppConfig::AppConfig(QObject *parent)
    : QObject(parent)
{
    QString configPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(configPath);
    m_settings = new QSettings(configPath + "/config.ini", QSettings::IniFormat, this);

    // 设置默认值
    if (!m_settings->contains("ai/provider")) {
        m_settings->setValue("ai/provider", "DeepSeek");
        m_settings->setValue("ai/apiKey", "");
        m_settings->setValue("ai/baseUrl", "https://api.deepseek.com/v1");
        m_settings->setValue("ai/modelName", "deepseek-chat");
        m_settings->setValue("music/apiBaseUrl", "");
        m_settings->setValue("music/apiToken", "");
        m_settings->setValue("weather/apiKey", "");
        m_settings->setValue("weather/defaultCity", "北京");
        m_settings->setValue("tts/token", "");
        m_settings->setValue("stt/provider", "Suol");
        m_settings->setValue("stt/token", "");
        m_settings->setValue("ui/windowWidth", 1024);
        m_settings->setValue("ui/windowHeight", 768);
        m_settings->setValue("ui/lastActiveTab", 0);
        m_settings->sync();
    }

    Logger::instance()->info("AppConfig", "配置已加载: " + configPath + "/config.ini");
}

AppConfig::~AppConfig()
{
    save();
}

AppConfig* AppConfig::instance()
{
    if (!s_instance) {
        s_instance = new AppConfig();
    }
    return s_instance;
}

// === AI模型配置 ===
void AppConfig::setAiProvider(const QString &provider)
{
    m_settings->setValue("ai/provider", provider);
    emit configChanged("ai/provider");
}

QString AppConfig::aiProvider() const
{
    return m_settings->value("ai/provider", "DeepSeek").toString();
}

void AppConfig::setAiApiKey(const QString &apiKey)
{
    m_settings->setValue("ai/apiKey", apiKey);
    emit configChanged("ai/apiKey");
}

QString AppConfig::aiApiKey() const
{
    return m_settings->value("ai/apiKey").toString();
}

void AppConfig::setAiBaseUrl(const QString &url)
{
    m_settings->setValue("ai/baseUrl", url);
    emit configChanged("ai/baseUrl");
}

QString AppConfig::aiBaseUrl() const
{
    return m_settings->value("ai/baseUrl", "https://api.deepseek.com/v1").toString();
}

void AppConfig::setAiModelName(const QString &model)
{
    m_settings->setValue("ai/modelName", model);
    emit configChanged("ai/modelName");
}

QString AppConfig::aiModelName() const
{
    return m_settings->value("ai/modelName", "deepseek-chat").toString();
}

// === 音乐服务配置 ===
void AppConfig::setMusicApiBaseUrl(const QString &url)
{
    m_settings->setValue("music/apiBaseUrl", url);
    emit configChanged("music/apiBaseUrl");
}

QString AppConfig::musicApiBaseUrl() const
{
    return m_settings->value("music/apiBaseUrl").toString();
}

void AppConfig::setMusicApiToken(const QString &token)
{
    m_settings->setValue("music/apiToken", token);
    emit configChanged("music/apiToken");
}

QString AppConfig::musicApiToken() const
{
    return m_settings->value("music/apiToken", "").toString();
}

// === 天气服务配置 ===
void AppConfig::setWeatherApiKey(const QString &apiKey)
{
    m_settings->setValue("weather/apiKey", apiKey);
    emit configChanged("weather/apiKey");
}

QString AppConfig::weatherApiKey() const
{
    return m_settings->value("weather/apiKey").toString();
}

// === TTS配置 ===
void AppConfig::setTtsToken(const QString &token)
{
    m_settings->setValue("tts/token", token);
    emit configChanged("tts/token");
}

QString AppConfig::ttsToken() const
{
    return m_settings->value("tts/token", "").toString();
}

void AppConfig::setSttProvider(const QString &provider)
{
    m_settings->setValue("stt/provider", provider);
    emit configChanged("stt/provider");
}

QString AppConfig::sttProvider() const
{
    return m_settings->value("stt/provider", "Suol").toString();
}

void AppConfig::setSttToken(const QString &token)
{
    m_settings->setValue("stt/token", token);
    emit configChanged("stt/token");
}

QString AppConfig::sttToken() const
{
    return m_settings->value("stt/token", "").toString();
}

void AppConfig::setWeatherDefaultCity(const QString &city)
{
    m_settings->setValue("weather/defaultCity", city);
    emit configChanged("weather/defaultCity");
}

QString AppConfig::weatherDefaultCity() const
{
    return m_settings->value("weather/defaultCity", "北京").toString();
}

// === UI配置 ===
void AppConfig::setWindowSize(int width, int height)
{
    m_settings->setValue("ui/windowWidth", width);
    m_settings->setValue("ui/windowHeight", height);
}

int AppConfig::windowWidth() const
{
    return m_settings->value("ui/windowWidth", 1024).toInt();
}

int AppConfig::windowHeight() const
{
    return m_settings->value("ui/windowHeight", 768).toInt();
}

void AppConfig::setLastActiveTab(int index)
{
    m_settings->setValue("ui/lastActiveTab", index);
}

int AppConfig::lastActiveTab() const
{
    return m_settings->value("ui/lastActiveTab", 0).toInt();
}

// === 通用读写 ===
void AppConfig::setValue(const QString &key, const QVariant &value)
{
    m_settings->setValue(key, value);
    emit configChanged(key);
}

QVariant AppConfig::value(const QString &key, const QVariant &defaultValue) const
{
    return m_settings->value(key, defaultValue);
}

bool AppConfig::contains(const QString &key) const
{
    return m_settings->contains(key);
}

void AppConfig::save()
{
    m_settings->sync();
}

void AppConfig::load()
{
    // QSettings自动从文件加载，此方法用于强制重新读取
    emit configChanged("*");
}
