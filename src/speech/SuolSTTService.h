#ifndef SUOLSTTSERVICE_H
#define SUOLSTTSERVICE_H

#include "HttpSTTService.h"

/**
 * @brief 搜了语音识别服务实现
 *
 * 通过api.suol.cc的语音识别API实现语音转文字功能。
 * 继承HttpSTTService复用音频录制和网络传输逻辑。
 */
class SuolSTTService : public HttpSTTService
{
    Q_OBJECT

public:
    explicit SuolSTTService(QObject *parent = nullptr);

    void setToken(const QString &token) override;
    QString serviceName() const override;

protected:
    QUrl buildApiUrl() override;
    QByteArray buildRequestBody(const QByteArray &audioData) override;
    void sendAudioData(const QByteArray &audioData) override;
    QString parseResponse(const QByteArray &responseData) override;
    QList<QPair<QByteArray, QByteArray>> additionalHeaders() const override;

private:
    QString m_token;
};

#endif // SUOLSTTSERVICE_H
