#include "WeatherWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>

WeatherWidget::WeatherWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUi();
}

void WeatherWidget::updateCurrentWeather(const Weather::CurrentWeather &data)
{
    m_cityLabel->setText(data.cityName());
    m_tempLabel->setText(QString("%1°C").arg(data.temperature(), 0, 'f', 1));
    m_descLabel->setText(data.description());
    m_detailLabel->setText(
        QString("体感温度: %1°C | 湿度: %2% | 风速: %3 km/h %4")
            .arg(data.feelsLike(), 0, 'f', 1)
            .arg(data.humidity())
            .arg(data.windSpeed(), 0, 'f', 1)
            .arg(data.windDir()));
}

void WeatherWidget::updateHourlyForecast(const QList<Weather::HourlyForecast> &data)
{
    QLayoutItem *item;
    while ((item = m_hourlyLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

    for (const auto &hour : data) {
        QWidget *card = new QWidget();
        card->setFixedSize(70, 100);
        card->setStyleSheet("QWidget { background: white; border: 1px solid #eee; border-radius: 8px; }");

        QVBoxLayout *cardLayout = new QVBoxLayout(card);
        cardLayout->setContentsMargins(5, 8, 5, 8);
        cardLayout->setSpacing(4);

        QLabel *timeLbl = new QLabel(hour.time().toString("hh:mm"));
        timeLbl->setStyleSheet("font-size: 11px; color: #333;");
        timeLbl->setAlignment(Qt::AlignCenter);

        QLabel *iconLbl = new QLabel(hour.iconCode());
        iconLbl->setStyleSheet("font-size: 20px; color: #1976d2;");
        iconLbl->setAlignment(Qt::AlignCenter);

        QLabel *tempLbl = new QLabel(QString("%1°").arg(hour.temperature(), 0, 'f', 0));
        tempLbl->setStyleSheet("font-size: 14px; font-weight: bold; color: #d32f2f;");
        tempLbl->setAlignment(Qt::AlignCenter);

        cardLayout->addWidget(timeLbl);
        cardLayout->addWidget(iconLbl);
        cardLayout->addWidget(tempLbl);

        m_hourlyLayout->addWidget(card);
    }
    m_hourlyLayout->addStretch();
}

void WeatherWidget::updateDailyForecast(const QList<Weather::DailyForecast> &data)
{
    QLayoutItem *item;
    while ((item = m_dailyLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

    for (const auto &day : data) {
        QWidget *row = new QWidget();
        row->setStyleSheet("QWidget { background: white; border: 1px solid #eee; border-radius: 6px; }");

        QHBoxLayout *rowLayout = new QHBoxLayout(row);
        rowLayout->setContentsMargins(10, 8, 10, 8);

        QLabel *dateLbl = new QLabel(day.date().toString("MM/dd"));
        dateLbl->setStyleSheet("font-size: 13px; color: #333; min-width: 50px;");

        QLabel *descLbl = new QLabel(day.description());
        descLbl->setStyleSheet("font-size: 13px; color: #1976d2; min-width: 60px;");

        QLabel *tempLbl = new QLabel(QString("%1° / %2°").arg(day.tempLow(), 0, 'f', 0).arg(day.tempHigh(), 0, 'f', 0));
        tempLbl->setStyleSheet("font-size: 13px; font-weight: bold; color: #d32f2f;");

        rowLayout->addWidget(dateLbl);
        rowLayout->addWidget(descLbl);
        rowLayout->addStretch();
        rowLayout->addWidget(tempLbl);

        m_dailyLayout->addWidget(row);
    }
    m_dailyLayout->addStretch();
}

void WeatherWidget::updateAlerts(const QList<Weather::WeatherAlert> &data)
{
    if (data.isEmpty()) {
        m_alertLabel->setText("当前无天气预警");
        m_alertLabel->setStyleSheet("color: #4caf50; font-size: 13px; padding: 8px; background: #e8f5e9; border-radius: 6px;");
        return;
    }

    QStringList lines;
    for (const auto &alert : data) {
        lines.append(QString("[%1] %2").arg(alert.level(), alert.title()));
        if (!alert.text().isEmpty()) {
            lines.append(alert.text().left(100));
        }
    }
    m_alertLabel->setText(lines.join("\n"));
    m_alertLabel->setStyleSheet("color: #d32f2f; font-size: 13px; padding: 8px; background: #ffebee; border-radius: 6px;");
}

void WeatherWidget::updateMinutelyPrecip(const QList<Weather::MinutelyPrecip> &data)
{
    if (data.isEmpty()) {
        m_precipLabel->setText("无分钟降水数据");
        m_precipLabel->setStyleSheet("color: #666; font-size: 13px; padding: 8px; background: #f5f5f5; border-radius: 6px;");
        return;
    }

    bool hasRain = false;
    for (const auto &m : data) {
        if (m.precipitation() > 0) {
            hasRain = true;
            break;
        }
    }

    if (hasRain) {
        QStringList lines;
        lines.append("未来2小时有降水:");
        for (const auto &m : data) {
            if (m.precipitation() > 0) {
                lines.append(QString("  %1 - %2mm")
                    .arg(m.time().toString("hh:mm"))
                    .arg(m.precipitation(), 0, 'f', 1));
            }
        }
        m_precipLabel->setText(lines.join("\n"));
        m_precipLabel->setStyleSheet("color: #1565c0; font-size: 13px; padding: 8px; background: #e3f2fd; border-radius: 6px;");
    } else {
        m_precipLabel->setText("未来2小时无降水");
        m_precipLabel->setStyleSheet("color: #4caf50; font-size: 13px; padding: 8px; background: #e8f5e9; border-radius: 6px;");
    }
}

void WeatherWidget::updateAirQuality(const Weather::AirQuality &data)
{
    QString color;
    QString bg;
    if (data.aqi() <= 50) { color = "#4caf50"; bg = "#e8f5e9"; }
    else if (data.aqi() <= 100) { color = "#ff9800"; bg = "#fff3e0"; }
    else if (data.aqi() <= 150) { color = "#f44336"; bg = "#ffebee"; }
    else { color = "#9c27b0"; bg = "#f3e5f5"; }

    m_airLabel->setText(QString("空气质量: %1 (%2) | PM2.5: %3 | PM10: %4 | 主要污染物: %5")
        .arg(data.aqi()).arg(data.category())
        .arg(data.pm2p5()).arg(data.pm10())
        .arg(data.primary().isEmpty() ? "无" : data.primary()));
    m_airLabel->setStyleSheet(QString("color: %1; font-size: 13px; padding: 8px; background: %2; border-radius: 6px;").arg(color, bg));
}

void WeatherWidget::showError(const QString &message)
{
    m_cityLabel->setText("查询失败");
    m_tempLabel->setText("--");
    m_descLabel->setText(message);
    m_detailLabel->setText("");
}

void WeatherWidget::setupUi()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);

    // 搜索区域
    QHBoxLayout *searchLayout = new QHBoxLayout();
    m_cityInput = new QLineEdit(this);
    m_cityInput->setPlaceholderText("输入城市名查询天气...");
    m_cityInput->setStyleSheet("QLineEdit { border: 1px solid #ddd; border-radius: 15px; padding: 8px 15px; }");
    connect(m_cityInput, &QLineEdit::returnPressed, this, [this]() {
        emit weatherRequested(m_cityInput->text());
    });

    QPushButton *searchBtn = new QPushButton("查询", this);
    searchBtn->setStyleSheet("QPushButton { background-color: #1976d2; color: white; border: none; border-radius: 15px; padding: 8px 20px; }");
    connect(searchBtn, &QPushButton::clicked, this, [this]() {
        emit weatherRequested(m_cityInput->text());
    });

    QPushButton *refreshBtn = new QPushButton("刷新", this);
    refreshBtn->setStyleSheet("QPushButton { border: 1px solid #ddd; border-radius: 15px; padding: 8px 15px; }");
    connect(refreshBtn, &QPushButton::clicked, this, &WeatherWidget::refreshRequested);

    searchLayout->addWidget(m_cityInput);
    searchLayout->addWidget(searchBtn);
    searchLayout->addWidget(refreshBtn);
    mainLayout->addLayout(searchLayout);

    // 当前天气区域
    QWidget *currentArea = new QWidget(this);
    currentArea->setStyleSheet("background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #e3f2fd, stop:1 #bbdefb);"
                               "border-radius: 12px;");
    currentArea->setMinimumHeight(150);

    QVBoxLayout *currentLayout = new QVBoxLayout(currentArea);
    currentLayout->setContentsMargins(20, 15, 20, 15);

    m_cityLabel = new QLabel("等待查询...", currentArea);
    m_cityLabel->setStyleSheet("font-size: 20px; font-weight: bold; color: #1565c0;");

    m_tempLabel = new QLabel("--°C", currentArea);
    m_tempLabel->setStyleSheet("font-size: 48px; font-weight: bold; color: #0d47a1;");

    m_descLabel = new QLabel("", currentArea);
    m_descLabel->setStyleSheet("font-size: 16px; color: #42a5f5;");

    m_detailLabel = new QLabel("", currentArea);
    m_detailLabel->setStyleSheet("font-size: 13px; color: #666;");

    currentLayout->addWidget(m_cityLabel);
    currentLayout->addWidget(m_tempLabel);
    currentLayout->addWidget(m_descLabel);
    currentLayout->addWidget(m_detailLabel);

    mainLayout->addWidget(currentArea);

    // 空气质量
    m_airLabel = new QLabel("空气质量: --", this);
    m_airLabel->setStyleSheet("color: #666; font-size: 13px; padding: 8px; background: #f5f5f5; border-radius: 6px;");
    mainLayout->addWidget(m_airLabel);

    // 天气预警
    m_alertLabel = new QLabel("天气预警: --", this);
    m_alertLabel->setStyleSheet("color: #666; font-size: 13px; padding: 8px; background: #f5f5f5; border-radius: 6px;");
    m_alertLabel->setWordWrap(true);
    mainLayout->addWidget(m_alertLabel);

    // 分钟降水
    m_precipLabel = new QLabel("分钟降水: --", this);
    m_precipLabel->setStyleSheet("color: #666; font-size: 13px; padding: 8px; background: #f5f5f5; border-radius: 6px;");
    mainLayout->addWidget(m_precipLabel);

    // 24小时预报标题
    QLabel *hourlyTitle = new QLabel("24小时预报", this);
    hourlyTitle->setStyleSheet("font-size: 15px; font-weight: bold; color: #333;");
    mainLayout->addWidget(hourlyTitle);

    // 24小时预报区域
    QScrollArea *hourlyScroll = new QScrollArea(this);
    hourlyScroll->setWidgetResizable(true);
    hourlyScroll->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    hourlyScroll->setFixedHeight(120);
    hourlyScroll->setStyleSheet("QScrollArea { border: none; }");

    m_hourlyContainer = new QWidget();
    m_hourlyLayout = new QHBoxLayout(m_hourlyContainer);
    m_hourlyLayout->setContentsMargins(0, 0, 0, 0);
    m_hourlyLayout->setSpacing(8);
    m_hourlyLayout->addStretch();

    hourlyScroll->setWidget(m_hourlyContainer);
    mainLayout->addWidget(hourlyScroll);

    // 7天预报标题
    QLabel *dailyTitle = new QLabel("7天预报", this);
    dailyTitle->setStyleSheet("font-size: 15px; font-weight: bold; color: #333;");
    mainLayout->addWidget(dailyTitle);

    // 7天预报区域
    QScrollArea *dailyScroll = new QScrollArea(this);
    dailyScroll->setWidgetResizable(true);
    dailyScroll->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    dailyScroll->setStyleSheet("QScrollArea { border: none; }");

    m_dailyContainer = new QWidget();
    m_dailyLayout = new QVBoxLayout(m_dailyContainer);
    m_dailyLayout->setContentsMargins(0, 0, 0, 0);
    m_dailyLayout->setSpacing(6);
    m_dailyLayout->addStretch();

    dailyScroll->setWidget(m_dailyContainer);
    mainLayout->addWidget(dailyScroll);
}
