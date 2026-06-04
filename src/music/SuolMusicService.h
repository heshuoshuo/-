#ifndef SUOLMUSICSERVICE_H
#define SUOLMUSICSERVICE_H

#include "MusicService.h"
#include <QNetworkAccessManager>
#include <QList>

/// @brief QQ音乐服务实现（通过api.suol.cc聚合接口）
class SuolMusicService : public MusicService
{
    Q_OBJECT

public:
    explicit SuolMusicService(const QString &token, QObject *parent = nullptr);

    void search(const QString &keyword, int limit = 5) override;
    void getPlayUrl(const QString &trackId) override;
    QString serviceName() const override;

private slots:
    void onSearchReply(QNetworkReply *reply);

private:
    QNetworkAccessManager *m_networkManager;
    QString m_token;
    QList<MusicTrack> m_pendingResults;
    int m_pendingCount = 0;
    int m_expectedCount = 0;
};

#endif // SUOLMUSICSERVICE_H
