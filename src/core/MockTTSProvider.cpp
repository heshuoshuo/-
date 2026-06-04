#include "MockTTSProvider.h"
#include "Logger.h"
#include <QTimer>

MockTTSProvider::MockTTSProvider(QObject *parent)
    : TTSProvider(parent)
    , m_speaking(false)
{
}

void MockTTSProvider::speak(const QString &text)
{
    Logger::instance()->info("MockTTSProvider",
        QString("模拟语音合成: %1").arg(text.left(50)));

    m_speaking = true;
    emit speechStarted();

    // 模拟播放时长：每100字1秒，最少1秒
    int duration = qMax(1000, text.length() * 10);
    QTimer::singleShot(duration, this, [this]() {
        if (m_speaking) {
            m_speaking = false;
            emit speechFinished();
        }
    });
}

void MockTTSProvider::stop()
{
    m_speaking = false;
}

bool MockTTSProvider::isSpeaking() const
{
    return m_speaking;
}

QString MockTTSProvider::serviceName() const
{
    return "模拟TTS";
}
