#include "HttpTTSProvider.h"
#include "Logger.h"
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QUrl>

HttpTTSProvider::HttpTTSProvider(QObject *parent)
    : TTSProvider(parent)
    , m_networkManager(new QNetworkAccessManager(this))
    , m_speaking(false)
{
    m_audioOutput = new QAudioOutput(this);
    m_audioOutput->setVolume(1.0);
    m_player = new QMediaPlayer(this);
    m_player->setAudioOutput(m_audioOutput);

    connect(m_networkManager, &QNetworkAccessManager::finished,
            this, &HttpTTSProvider::handleNetworkReply);
    connect(m_player, &QMediaPlayer::playbackStateChanged,
            this, &HttpTTSProvider::onPlaybackStateChanged);
}

HttpTTSProvider::~HttpTTSProvider()
{
}

void HttpTTSProvider::speak(const QString &text)
{
    QString msg = text.left(500);
    msg.replace("\n", "。");

    QUrl url = buildUrl(msg);
    if (!url.isValid()) {
        Logger::instance()->error("HttpTTSProvider", "无效的TTS请求URL");
        return;
    }

    m_speaking = true;
    m_networkManager->get(QNetworkRequest(url));
}

void HttpTTSProvider::stop()
{
    m_speaking = false;
    m_player->stop();
}

bool HttpTTSProvider::isSpeaking() const
{
    return m_speaking;
}

void HttpTTSProvider::handleNetworkReply(QNetworkReply *reply)
{
    reply->deleteLater();

    if (reply->error() != QNetworkReply::NoError) {
        Logger::instance()->error("HttpTTSProvider",
            "语音合成请求失败: " + reply->errorString());
        emit errorOccurred(reply->errorString());
        return;
    }

    QJsonDocument doc = QJsonDocument::fromJson(reply->readAll());
    if (doc.isNull()) return;

    QJsonObject root = doc.object();
    if (root["code"].toInt() != 200) {
        Logger::instance()->error("HttpTTSProvider",
            "语音合成失败: " + root["msg"].toString());
        emit errorOccurred(root["msg"].toString());
        return;
    }

    QString mp3Url = root["tts"].toString();
    if (!mp3Url.isEmpty()) {
        m_player->setSource(QUrl(mp3Url));
        m_player->play();
        emit speechStarted();
    }
}

void HttpTTSProvider::onPlaybackStateChanged(QMediaPlayer::PlaybackState state)
{
    if (state == QMediaPlayer::StoppedState && m_speaking) {
        m_speaking = false;
        emit speechFinished();
    }
}
