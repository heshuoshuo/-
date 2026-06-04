#ifndef GIFRESOURCECACHE_H
#define GIFRESOURCECACHE_H

#include <QObject>
#include <QMap>
#include <QMovie>
#include <QPixmap>
#include "AnimationState.h"

/**
 * @brief GIF资源缓存管理器
 *
 * 负责GIF动画资源的异步加载和缓存管理。
 * 使用预加载策略，应用启动时加载所有GIF资源。
 * 通过QMovie管理GIF的帧解码和播放。
 */
class GifResourceCache : public QObject
{
    Q_OBJECT

public:
    explicit GifResourceCache(QObject *parent = nullptr);
    ~GifResourceCache();

    /// 预加载所有GIF资源
    void preloadAll();

    /// 预加载指定状态的GIF
    void preload(Animation::State state);

    /// 获取指定状态的QMovie（如果未加载则触发异步加载）
    QMovie* getMovie(Animation::State state);

    /// 获取指定状态的静态图片（PNG等）
    QPixmap getPixmap(Animation::State state) const;

    /// 检查指定状态是否为静态图片
    bool isStaticImage(Animation::State state) const;

    /// 检查指定状态的资源是否已加载
    bool isLoaded(Animation::State state) const;

signals:
    /// GIF加载完成
    void gifLoaded(Animation::State state, QMovie *movie);

    /// 所有GIF加载完成
    void allGifsLoaded();

private:
    QMap<Animation::State, QMovie*> m_cache;       ///< 缓存的QMovie
    QMap<Animation::State, QPixmap> m_staticImages; ///< 缓存的静态图片
    int m_loadedCount = 0;                          ///< 已加载计数
    int m_totalCount = 6;                           ///< 总数（6种状态）
};

#endif // GIFRESOURCECACHE_H
