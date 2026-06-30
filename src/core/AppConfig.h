#ifndef APPCONFIG_H
#define APPCONFIG_H

#include <QObject>
#include <QSettings>
#include <QString>
#include <QVariant>

/**
 * @brief 应用配置管理类 - 单例模式
 *
 * 使用QSettings实现配置的持久化存储。
 * 管理AI模型、音乐服务、天气服务等所有可配置项。
 */
class AppConfig : public QObject
{
    Q_OBJECT

public:
    static AppConfig* instance();

    // === AI模型配置 ===
    void setAiProvider(const QString &provider);
    QString aiProvider() const;

    void setAiApiKey(const QString &apiKey);
    QString aiApiKey() const;

    void setAiBaseUrl(const QString &url);
    QString aiBaseUrl() const;

    void setAiModelName(const QString &model);
    QString aiModelName() const;

    // === 音乐服务配置 ===
    void setMusicApiBaseUrl(const QString &url);
    QString musicApiBaseUrl() const;

    void setMusicApiToken(const QString &token);
    QString musicApiToken() const;

    // === 天气服务配置 ===
    void setWeatherApiKey(const QString &apiKey);
    QString weatherApiKey() const;

    // === TTS配置 ===
    void setTtsToken(const QString &token);
    QString ttsToken() const;

    // === STT配置 ===
    void setSttProvider(const QString &provider);
    QString sttProvider() const;

    void setSttToken(const QString &token);
    QString sttToken() const;

    void setWeatherDefaultCity(const QString &city);
    QString weatherDefaultCity() const;

    // === UI配置 ===
    void setWindowSize(int width, int height);
    int windowWidth() const;
    int windowHeight() const;

    void setLastActiveTab(int index);
    int lastActiveTab() const;

    // === 通用读写 ===
    void setValue(const QString &key, const QVariant &value);
    QVariant value(const QString &key, const QVariant &defaultValue = QVariant()) const;
    bool contains(const QString &key) const;

    /// 立即保存到磁盘
    void save();

    /// 从磁盘重新加载
    void load();

signals:
    void configChanged(const QString &key);

private:
    explicit AppConfig(QObject *parent = nullptr);
    ~AppConfig();

    static AppConfig *s_instance;
    QSettings *m_settings;
};

#endif // APPCONFIG_H
