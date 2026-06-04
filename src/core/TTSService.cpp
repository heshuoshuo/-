#include "TTSService.h"
#include "Logger.h"
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QUrl>

TTSService::TTSService(QObject *parent)
    : QObject(parent)
    , m_networkManager(new QNetworkAccessManager(this))
    , m_speaking(false)
{
    // 初始化音频播放设备
    m_audioOutput = new QAudioOutput(this);
    m_audioOutput->setVolume(1.0);
    m_player = new QMediaPlayer(this);
    m_player->setAudioOutput(m_audioOutput);

    // TTS API响应处理
    connect(m_networkManager, &QNetworkAccessManager::finished,
            this, [this](QNetworkReply *reply) {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) {
            Logger::instance()->error("TTS", "语音合成请求失败: " + reply->errorString());
            emit errorOccurred(reply->errorString());
            return;
        }
        QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
        if (doc.isNull()) return;
        QJsonObject root = doc.object();
        if (root["code"].toInt() != 200) {
            Logger::instance()->error("TTS", "语音合成失败: " + root["msg"].toString());
            emit errorOccurred(root["msg"].toString());
            return;
        }
        QString mp3Url = root["tts"].toString();
        if (!mp3Url.isEmpty()) {
            m_player->setSource(QUrl(mp3Url));
            m_player->play();
            emit speechStarted();
        }
    });

    // 播放状态变化：自然播放完毕时通知
    connect(m_player, &QMediaPlayer::playbackStateChanged,
            this, [this](QMediaPlayer::PlaybackState state) {
        if (state == QMediaPlayer::StoppedState && m_speaking) {
            m_speaking = false;
            emit speechFinished();
        }
    });
}

void TTSService::setToken(const QString &token)
{
    m_token = token;
}

void TTSService::speak(const QString &text)
{
    if (m_token.isEmpty()) {
        Logger::instance()->info("TTS", "TTS Token未设置，请在设置中配置");
        return;
    }

    // 截取前500字避免请求过长
    QString msg = text.left(500);
    msg.replace("\n", "。");

    // 百度-度雨萌邻家女孩(id=6543)
    QString url = QString("https://api.suol.cc/v1/zs_tts.php?m_token=%1&type=baidu&msg=%2&id=6543")
                      .arg(m_token, QUrl::toPercentEncoding(msg));

    m_speaking = true;
    m_networkManager->get(QNetworkRequest(QUrl(url)));
}

void TTSService::stop()
{
    m_speaking = false;
    m_player->stop();
}

bool TTSService::isSpeaking() const
{
    return m_speaking;
}
