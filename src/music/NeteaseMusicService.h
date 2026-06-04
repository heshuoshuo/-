#ifndef NETEASEMUSICSERVICE_H
#define NETEASEMUSICSERVICE_H

#include "HttpMusicService.h"

/**
 * @brief 网易云音乐服务实现
 *
 * 通过music.163.com API实现音乐搜索。
 * 继承HttpMusicService复用网络请求逻辑，只需实现URL构建和JSON解析。
 *
 * OOP知识点：
 * - 继承：复用父类的HTTP网络能力
 * - 纯虚函数实现：实现parseReply()解析网易云API响应
 * - 封装：隐藏API地址和参数构建细节
 */
class NeteaseMusicService : public HttpMusicService
{
    Q_OBJECT

public:
    explicit NeteaseMusicService(QObject *parent = nullptr);

    void search(const QString &keyword, int limit = 20) override;
    void getPlayUrl(const QString &trackId) override;
    QString serviceName() const override;

protected:
    bool parseReply(QNetworkReply *reply) override;
};

#endif // NETEASEMUSICSERVICE_H
