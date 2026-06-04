#ifndef HTTPTSPROVIDER_H
#define HTTPTSPROVIDER_H

#include "TTSProvider.h"
#include <QNetworkAccessManager>
#include <QMediaPlayer>
#include <QAudioOutput>

/**
 * @brief 基于HTTP的TTS中间层
 *
 * 封装HTTP请求和音频播放的公共逻辑。
 * 子类只需实现buildUrl()构建API特定的请求URL。
 *
 * OOP知识点：
 * - 继承：复用基类接口，扩展HTTP和音频播放能力
 * - protected成员：子类可访问网络管理器和音频播放器
 * - 模板方法模式：speak()调用buildUrl()，子类提供具体实现
 */
class HttpTTSProvider : public TTSProvider
{
    Q_OBJECT

public:
    explicit HttpTTSProvider(QObject *parent = nullptr);
    ~HttpTTSProvider() override;

    // 实现TTSProvider纯虚函数
    void speak(const QString &text) override;
    void stop() override;
    bool isSpeaking() const override;

protected:
    /// @brief 构建TTS API请求URL（子类实现）
    /// @param text 要朗读的文本
    /// @return API请求URL
    virtual QUrl buildUrl(const QString &text) = 0;

    QNetworkAccessManager *m_networkManager;
    QMediaPlayer *m_player;
    QAudioOutput *m_audioOutput;
    bool m_speaking;

private:
    void handleNetworkReply(QNetworkReply *reply);
    void onPlaybackStateChanged(QMediaPlayer::PlaybackState state);
};

#endif // HTTPTSPROVIDER_H
