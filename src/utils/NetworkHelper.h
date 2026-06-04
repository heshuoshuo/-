#ifndef NETWORKHELPER_H
#define NETWORKHELPER_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QNetworkRequest>
#include <QTimer>
#include <QJsonDocument>
#include <QJsonObject>

/**
 * @brief 网络请求辅助类
 *
 * 封装QNetworkAccessManager，提供超时控制、自动重试、
 * 通用请求头设置等功能。所有HTTP请求通过此类统一管理。
 */
class NetworkHelper : public QObject
{
    Q_OBJECT

public:
    explicit NetworkHelper(QObject *parent = nullptr);

    /// @brief 设置请求超时时间
    /// @param msec 超时毫秒数，默认30000ms
    void setTimeout(int msec);

    /// @brief 设置失败后的最大重试次数
    /// @param retries 重试次数，默认3
    void setMaxRetries(int retries);

    /// @brief 发送GET请求
    /// @param request 已构建好的网络请求
    void get(const QNetworkRequest &request);

    /// @brief 发送POST请求（JSON数据）
    /// @param request 已构建好的网络请求
    /// @param json 要发送的JSON文档
    void post(const QNetworkRequest &request, const QJsonDocument &json);

    /// @brief 发送POST请求（原始字节数据）
    /// @param request 已构建好的网络请求
    /// @param data 要发送的原始数据
    void post(const QNetworkRequest &request, const QByteArray &data);

    /// @brief 创建带有通用请求头的网络请求
    /// @param url 请求URL
    /// @param bearerToken 可选的Bearer认证令牌
    /// @return 配置好的QNetworkRequest对象
    QNetworkRequest createRequest(const QString &url,
                                  const QString &bearerToken = QString());

signals:
    /// 请求成功完成
    void requestCompleted(QNetworkReply *reply);

    /// 请求失败
    void requestFailed(const QString &errorMessage, int httpStatusCode);

private slots:
    void onReplyFinished(QNetworkReply *reply);
    void onTimeout(QNetworkReply *reply);

private:
    void setupTimeout(QNetworkReply *reply);
    void retryOrFail(QNetworkReply *reply, const QString &error);

    QNetworkAccessManager *m_networkManager;
    int m_timeoutMsec = 30000;
    int m_maxRetries = 3;

    struct RequestInfo {
        QNetworkRequest request;
        QByteArray postData;
        int retryCount = 0;
    };

    QMap<QNetworkReply*, RequestInfo> m_pendingRequests;
    QMap<QNetworkReply*, QTimer*> m_timers;
};

#endif // NETWORKHELPER_H
