#include "SettingsWidget.h"
#include "AppConfig.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QGroupBox>

SettingsWidget::SettingsWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
    loadSettings();
}

void SettingsWidget::loadSettings()
{
    AppConfig *config = AppConfig::instance();

    m_providerCombo->setCurrentText(config->aiProvider());
    m_apiKeyEdit->setText(config->aiApiKey());
    m_baseUrlEdit->setText(config->aiBaseUrl());
    m_modelEdit->setText(config->aiModelName());

    m_musicApiUrlEdit->setText(config->musicApiBaseUrl());
    m_musicApiTokenEdit->setText(config->musicApiToken());

    m_weatherApiKeyEdit->setText(config->weatherApiKey());
    m_defaultCityEdit->setText(config->weatherDefaultCity());

    m_ttsTokenEdit->setText(config->ttsToken());
    m_sttTokenEdit->setText(config->sttToken());
}

void SettingsWidget::onSaveClicked()
{
    AppConfig *config = AppConfig::instance();

    config->setAiProvider(m_providerCombo->currentText());
    config->setAiApiKey(m_apiKeyEdit->text());
    config->setAiBaseUrl(m_baseUrlEdit->text());
    config->setAiModelName(m_modelEdit->text());

    config->setMusicApiBaseUrl(m_musicApiUrlEdit->text());
    config->setMusicApiToken(m_musicApiTokenEdit->text());

    config->setWeatherApiKey(m_weatherApiKeyEdit->text());
    config->setWeatherDefaultCity(m_defaultCityEdit->text());

    config->setTtsToken(m_ttsTokenEdit->text());
    config->setSttToken(m_sttTokenEdit->text());

    config->save();

    m_statusLabel->setText("设置已保存");
    m_statusLabel->setStyleSheet("color: green; font-size: 12px;");

    emit settingsChanged();
    emit apiConfigChanged();
}

void SettingsWidget::setupUi()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);

    QLabel *title = new QLabel("设置", this);
    title->setStyleSheet("font-size: 24px; font-weight: bold; color: #333; margin-bottom: 10px;");
    mainLayout->addWidget(title);

    QTabWidget *tabs = new QTabWidget(this);
    tabs->addTab(createAiConfigTab(), "AI模型配置");
    tabs->addTab(createMusicConfigTab(), "音乐配置");
    tabs->addTab(createWeatherConfigTab(), "天气配置");
    tabs->addTab(createTtsConfigTab(), "语音配置");
    mainLayout->addWidget(tabs);

    // 保存按钮和状态
    QHBoxLayout *bottomLayout = new QHBoxLayout();
    m_statusLabel = new QLabel("", this);
    m_statusLabel->setStyleSheet("color: #666; font-size: 12px;");

    QPushButton *saveBtn = new QPushButton("保存设置", this);
    saveBtn->setStyleSheet("QPushButton { background-color: #1976d2; color: white; border: none; border-radius: 6px; padding: 8px 24px; font-size: 14px; }"
                           "QPushButton:hover { background-color: #1565c0; }");
    connect(saveBtn, &QPushButton::clicked, this, &SettingsWidget::onSaveClicked);

    bottomLayout->addWidget(m_statusLabel);
    bottomLayout->addStretch();
    bottomLayout->addWidget(saveBtn);
    mainLayout->addLayout(bottomLayout);
}

QWidget* SettingsWidget::createAiConfigTab()
{
    QWidget *tab = new QWidget();
    QFormLayout *layout = new QFormLayout(tab);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(12);

    m_providerCombo = new QComboBox(tab);
    m_providerCombo->addItems({"DeepSeek", "Custom OpenAI-Compatible"});

    m_apiKeyEdit = new QLineEdit(tab);
    m_apiKeyEdit->setEchoMode(QLineEdit::Password);
    m_apiKeyEdit->setPlaceholderText("输入API Key");

    m_baseUrlEdit = new QLineEdit(tab);
    m_baseUrlEdit->setPlaceholderText("https://api.deepseek.com/v1");

    m_modelEdit = new QLineEdit(tab);
    m_modelEdit->setPlaceholderText("deepseek-chat");

    layout->addRow("服务商:", m_providerCombo);
    layout->addRow("API Key:", m_apiKeyEdit);
    layout->addRow("API地址:", m_baseUrlEdit);
    layout->addRow("模型名称:", m_modelEdit);

    return tab;
}

QWidget* SettingsWidget::createMusicConfigTab()
{
    QWidget *tab = new QWidget();
    QFormLayout *layout = new QFormLayout(tab);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(12);

    m_musicApiUrlEdit = new QLineEdit(tab);
    m_musicApiUrlEdit->setPlaceholderText("https://api.suol.cc/v1/yy_sq.php");

    m_musicApiTokenEdit = new QLineEdit(tab);
    m_musicApiTokenEdit->setEchoMode(QLineEdit::Password);
    m_musicApiTokenEdit->setPlaceholderText("输入音乐API认证令牌");

    QLabel *hint = new QLabel("音乐服务使用搜了API，支持QQ音乐等多音源。\n"
                              "获取地址: https://api.suol.cc", tab);
    hint->setStyleSheet("color: #666; font-size: 12px;");
    hint->setWordWrap(true);

    layout->addRow("API地址:", m_musicApiUrlEdit);
    layout->addRow("API Token:", m_musicApiTokenEdit);
    layout->addRow("", hint);

    return tab;
}

QWidget* SettingsWidget::createWeatherConfigTab()
{
    QWidget *tab = new QWidget();
    QFormLayout *layout = new QFormLayout(tab);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(12);

    m_weatherApiKeyEdit = new QLineEdit(tab);
    m_weatherApiKeyEdit->setEchoMode(QLineEdit::Password);
    m_weatherApiKeyEdit->setPlaceholderText("输入和风天气API Key");

    m_defaultCityEdit = new QLineEdit(tab);
    m_defaultCityEdit->setPlaceholderText("北京");

    QLabel *hint = new QLabel("天气服务使用和风天气API，请前往 https://dev.qweather.com 注册获取API Key。", tab);
    hint->setStyleSheet("color: #666; font-size: 12px;");
    hint->setWordWrap(true);

    layout->addRow("API Key:", m_weatherApiKeyEdit);
    layout->addRow("默认城市:", m_defaultCityEdit);
    layout->addRow("", hint);

    return tab;
}

QWidget* SettingsWidget::createTtsConfigTab()
{
    QWidget *tab = new QWidget();
    QFormLayout *layout = new QFormLayout(tab);
    layout->setContentsMargins(20, 20, 20, 20);
    layout->setSpacing(12);

    m_ttsTokenEdit = new QLineEdit(tab);
    m_ttsTokenEdit->setEchoMode(QLineEdit::Password);
    m_ttsTokenEdit->setPlaceholderText("输入TTS接口认证令牌");

    m_sttTokenEdit = new QLineEdit(tab);
    m_sttTokenEdit->setEchoMode(QLineEdit::Password);
    m_sttTokenEdit->setPlaceholderText("输入语音识别接口认证令牌");

    QLabel *hint = new QLabel("语音合成使用在线TTS API，语音识别使用搜了API音频转文字接口。\n"
                               "真实Token只保存在本地配置中，不要提交到Git仓库。", tab);
    hint->setStyleSheet("color: #666; font-size: 12px;");
    hint->setWordWrap(true);

    layout->addRow("TTS Token:", m_ttsTokenEdit);
    layout->addRow("STT Token:", m_sttTokenEdit);
    layout->addRow("", hint);

    return tab;
}
