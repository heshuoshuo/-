#ifndef TTSSERVICE_H
#define TTSSERVICE_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QMediaPlayer>
#include <QAudioOutput>

/**
 * @brief 在线语音合成服务
 *
 * 封装TTS API调用和音频播放，从DigitalHuman中提取。
 * 使用百度度雨萌邻家女孩语音，通过suol.cc代理API。
 *
 * OOP知识点：
 * - 单一职责：只负责语音合成和播放
 * - 封装：隐藏TTS API调用细节
 * - 信号槽：通过信号通知播放状态变化
 */
class TTSService : public QObject
{
    Q_OBJECT

public:
    explicit TTSService(QObject *parent = nullptr);

    /// 设置TTS API认证令牌
    void setToken(const QString &token);

    /// 合成并播放语音
    /// @param text 要朗读的文本（自动截取前500字）
    void speak(const QString &text);

    /// 停止当前播放
    void stop();

    /// 是否正在播报
    bool isSpeaking() const;

signals:
    /// 语音播放开始
    void speechStarted();

    /// 语音播放结束（自然播放完毕）
    void speechFinished();

    /// 发生错误
    void errorOccurred(const QString &error);

private:
    QNetworkAccessManager *m_networkManager;  ///< 网络请求管理器
    QMediaPlayer *m_player;                   ///< 音频播放器
    QAudioOutput *m_audioOutput;              ///< 音频输出设备
    QString m_token;                          ///< API认证令牌
    bool m_speaking;                          ///< 是否正在播报
};

#endif // TTSSERVICE_H
