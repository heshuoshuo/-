#ifndef HTTPSTTSERVICE_H
#define HTTPSTTSERVICE_H
#include "STTService.h"
#include <QNetworkAccessManager>
#include <QAudioSource>
#include <QIODevice>

/**
 * @brief 基于HTTP的语音识别中间层
 *
 * 封装音频录制和HTTP传输的公共逻辑。
 * 子类只需实现buildApiUrl()和parseResponse()来对接不同的语音识别API。
 *
 * OOP知识点：
 * - 继承：复用STTService接口，扩展音频录制和网络能力
 * - protected成员：子类可访问网络管理器和录音设备
 * - 模板方法模式：录音→上传→解析流程统一，API细节由子类实现
 */
class HttpSTTService : public STTService
{
    Q_OBJECT

public:
    explicit HttpSTTService(QObject *parent = nullptr);
    ~HttpSTTService() override;

    void startListening() override;
    void stopListening() override;
    bool isListening() const override;

protected:
    /// @brief 构建API请求URL（子类实现）
    /// @return 语音识别API的完整URL
    virtual QUrl buildApiUrl() = 0;

    /// @brief 解析API响应（子类实现）
    /// @param responseData 响应数据
    /// @return 识别出的文本，空串表示解析失败
    virtual QString parseResponse(const QByteArray &responseData) = 0;

    /// @brief 获取请求头（子类可重写以添加自定义头）
    virtual QList<QPair<QByteArray, QByteArray>> additionalHeaders() const;

    /// @brief 构建请求体（子类可重写，默认直接发送原始音频）
    /// @param audioData 原始音频数据
    /// @return 处理后的请求体（如JSON+base64）
    virtual QByteArray buildRequestBody(const QByteArray &audioData);

    virtual void sendAudioData(const QByteArray &audioData);

    QNetworkAccessManager *m_networkManager;

private:

    QAudioSource *m_audioSource;
    QIODevice *m_audioDevice;
    QByteArray m_audioBuffer;
    bool m_listening;
};

#endif // HTTPSTTSERVICE_H
