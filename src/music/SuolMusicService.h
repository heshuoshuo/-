#ifndef SUOLMUSICSERVICE_H
#define SUOLMUSICSERVICE_H

#include "HttpMusicService.h"
#include <QList>

/**
 * @brief QQ音乐服务实现（通过api.suol.cc聚合接口）
 *
 * 继承HttpMusicService复用网络请求逻辑。
 * 使用并发请求模式：同时发起多个请求获取不同歌曲。
 *
 * OOP知识点：
 * - 继承：复用父类的HTTP网络能力
 * - 纯虚函数实现：实现parseReply()解析搜了API响应
 * - 多态：可与其他MusicService实现互换
 */
class SuolMusicService : public HttpMusicService
{
    Q_OBJECT

public:
    explicit SuolMusicService(const QString &token, QObject *parent = nullptr);

    void search(const QString &keyword, int limit = 5) override;
    void getPlayUrl(const QString &trackId) override;
    QString serviceName() const override;

protected:
    bool parseReply(QNetworkReply *reply) override;

private:
    QString m_token;
    QList<MusicTrack> m_pendingResults;
    int m_pendingCount = 0;
    int m_expectedCount = 0;
};

#endif // SUOLMUSICSERVICE_H
