#include "SuolTTSProvider.h"
#include "Logger.h"
#include <QUrl>

SuolTTSProvider::SuolTTSProvider(QObject *parent)
    : HttpTTSProvider(parent)
{
}

void SuolTTSProvider::setToken(const QString &token)
{
    m_token = token;
}

QString SuolTTSProvider::serviceName() const
{
    return "搜了TTS";
}

QUrl SuolTTSProvider::buildUrl(const QString &text)
{
    if (m_token.isEmpty()) {
        Logger::instance()->info("SuolTTSProvider", "TTS Token未设置，请在设置中配置");
        return QUrl();
    }

    // 百度-度雨萌邻家女孩(id=6543)
    return QUrl(QString("https://api.suol.cc/v1/zs_tts.php?m_token=%1&type=baidu&msg=%2&id=6543")
                    .arg(m_token, QUrl::toPercentEncoding(text)));
}
