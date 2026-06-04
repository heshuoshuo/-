#ifndef NETEASEMUSICSERVICE_H
#define NETEASEMUSICSERVICE_H

#include "MusicService.h"
#include <QNetworkAccessManager>

class NeteaseMusicService : public MusicService
{
    Q_OBJECT

public:
    explicit NeteaseMusicService(QObject *parent = nullptr);

    void search(const QString &keyword, int limit = 20) override;
    void getPlayUrl(const QString &trackId) override;
    QString serviceName() const override;

private slots:
    void onSearchReply(QNetworkReply *reply);

private:
    QNetworkAccessManager *m_networkManager;
};

#endif // NETEASEMUSICSERVICE_H
