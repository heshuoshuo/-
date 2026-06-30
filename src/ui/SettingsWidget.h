#ifndef SETTINGSWIDGET_H
#define SETTINGSWIDGET_H

#include <QWidget>
#include <QTabWidget>
#include <QLineEdit>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>

/**
 * @brief 设置界面组件
 *
 * 提供AI模型、音乐服务、天气服务的配置界面。
 * 包含API密钥输入、连接测试等功能。
 */
class SettingsWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SettingsWidget(QWidget *parent = nullptr);

    /// 从配置加载设置到界面
    void loadSettings();

signals:
    void settingsChanged();
    void apiConfigChanged();

private slots:
    void onSaveClicked();

private:
    void setupUi();
    QWidget* createAiConfigTab();
    QWidget* createMusicConfigTab();
    QWidget* createWeatherConfigTab();
    QWidget* createTtsConfigTab();

    // AI配置
    QComboBox *m_providerCombo;
    QLineEdit *m_apiKeyEdit;
    QLineEdit *m_baseUrlEdit;
    QLineEdit *m_modelEdit;

    // 音乐配置
    QLineEdit *m_musicApiUrlEdit;
    QLineEdit *m_musicApiTokenEdit;

    // 天气配置
    QLineEdit *m_weatherApiKeyEdit;
    QLineEdit *m_defaultCityEdit;

    // TTS/STT配置
    QLineEdit *m_ttsTokenEdit;
    QLineEdit *m_sttTokenEdit;

    // 状态
    QLabel *m_statusLabel;
};

#endif // SETTINGSWIDGET_H
