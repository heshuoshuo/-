#ifndef GEOLOCATION_H
#define GEOLOCATION_H

#include <QObject>
#include <QNetworkAccessManager>

/**
 * @brief IP地理定位辅助类
 *
 * 通过IP地址获取用户的大致地理位置（城市名）。
 * 使用免费的ip-api.com服务。
 */
class GeoLocation : public QObject
{
    Q_OBJECT

public:
    explicit GeoLocation(QObject *parent = nullptr);

    /// 发起IP定位请求
    void locate();

signals:
    /// 定位成功
    void locationFound(const QString &cityName);

    /// 定位失败
    void locationError(const QString &error);

private slots:
    void onReplyFinished(QNetworkReply *reply);

private:
    QNetworkAccessManager *m_networkManager;
};

#endif // GEOLOCATION_H
