#ifndef BAIDUSTTSERVICE_H
#define BAIDUSTTSERVICE_H

#include "HttpSTTService.h"

/**
 * @brief 百度语音识别服务实现
 *
 * 通过百度语音识别API实现语音转文字功能。
 * 继承HttpSTTService复用音频录制和网络传输逻辑。
 *
 * OOP知识点：
 * - 继承：复用父类的录音和HTTP能力
 * - 纯虚函数实现：只需实现buildApiUrl()和parseResponse()
 * - 封装：隐藏API地址和认证细节
 */
class BaiduSTTService : public HttpSTTService
{
    Q_OBJECT

public:
    explicit BaiduSTTService(QObject *parent = nullptr);

    void setToken(const QString &token) override;
    QString serviceName() const override;

protected:
    QUrl buildApiUrl() override;
    QString parseResponse(const QByteArray &responseData) override;
    QList<QNetworkRequest::RawHeaderPair> additionalHeaders() const override;

private:
    QString m_token;
};

#endif // BAIDUSTTSERVICE_H
