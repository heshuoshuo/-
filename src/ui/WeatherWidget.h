#ifndef WEATHERWIDGET_H
#define WEATHERWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include "WeatherData.h"

/// @brief 天气查询界面组件，展示当前天气、预报、预警和空气质量
class WeatherWidget : public QWidget
{
    Q_OBJECT

public:
    explicit WeatherWidget(QWidget *parent = nullptr);

    void updateCurrentWeather(const Weather::CurrentWeather &data);
    void updateHourlyForecast(const QList<Weather::HourlyForecast> &data);
    void updateDailyForecast(const QList<Weather::DailyForecast> &data);
    void updateAlerts(const QList<Weather::WeatherAlert> &data);
    void updateMinutelyPrecip(const QList<Weather::MinutelyPrecip> &data);
    void updateAirQuality(const Weather::AirQuality &data);
    void showError(const QString &message);

signals:
    void weatherRequested(const QString &city);
    void refreshRequested();

private:
    void setupUi();

    QLabel *m_cityLabel;
    QLabel *m_tempLabel;
    QLabel *m_descLabel;
    QLabel *m_detailLabel;

    QWidget *m_hourlyContainer;
    QHBoxLayout *m_hourlyLayout;

    QWidget *m_dailyContainer;
    QVBoxLayout *m_dailyLayout;

    // 新增区域
    QLabel *m_alertLabel;
    QLabel *m_precipLabel;
    QLabel *m_airLabel;

    QLineEdit *m_cityInput;
};

#endif // WEATHERWIDGET_H
