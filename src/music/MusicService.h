#ifndef MUSICSERVICE_H
#define MUSICSERVICE_H

#include <QObject>
#include <QList>
#include "MusicTrack.h"

/**
 * @brief 音乐服务抽象基类
 *
 * 定义音乐搜索和播放的通用接口。
 * 子类实现具体的音乐API调用。
 *
 * OOP知识点：纯虚函数定义接口，实现多态
 */
class MusicService : public QObject
{
    Q_OBJECT

public:
    explicit MusicService(QObject *parent = nullptr) : QObject(parent) {}
    virtual ~MusicService() {}

    // === 纯虚函数 ===

    /// @brief 搜索歌曲，结果通过searchCompleted信号返回
    /// @param keyword 搜索关键词
    /// @param limit 最大返回数量
    virtual void search(const QString &keyword, int limit = 20) = 0;

    /// @brief 获取歌曲播放地址，结果通过playUrlReady信号返回
    /// @param trackId 歌曲ID
    virtual void getPlayUrl(const QString &trackId) = 0;

    /// @brief 获取服务名称
    /// @return 服务商标识（如"QQ"、"Netease"）
    virtual QString serviceName() const = 0;

signals:
    /// 搜索结果就绪
    void searchCompleted(const QList<MusicTrack> &results);

    /// 播放地址就绪
    void playUrlReady(const QString &trackId, const QString &url);

    /// 查询出错
    void errorOccurred(const QString &error);
};

#endif // MUSICSERVICE_H
