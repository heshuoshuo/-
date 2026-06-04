#include "GifResourceCache.h"
#include "Logger.h"
#include <QFile>
#include <QDir>

GifResourceCache::GifResourceCache(QObject *parent)
    : QObject(parent)
{
}

GifResourceCache::~GifResourceCache()
{
    // QMovie对象由Qt的父子关系自动释放
}

void GifResourceCache::preloadAll()
{
    Logger::instance()->info("GifResourceCache", "开始预加载所有GIF资源");

    // 按顺序预加载所有状态的GIF
    QList<Animation::State> allStates = {
        Animation::State::Idle,
        Animation::State::Thinking,
        Animation::State::ThinkingToResult,
        Animation::State::OutputAnswer,
        Animation::State::MusicListening,
        Animation::State::WeatherOutput
    };

    m_loadedCount = 0;
    m_totalCount = allStates.size();

    for (auto state : allStates) {
        preload(state);
    }
}

void GifResourceCache::preload(Animation::State state)
{
    if (m_cache.contains(state) || m_staticImages.contains(state)) {
        return;  // 已加载
    }

    QString resourcePath = Animation::stateToResourcePath(state);

    // 检查资源文件是否存在
    if (!QFile::exists(resourcePath)) {
        Logger::instance()->warning("GifResourceCache",
            QString("资源不存在: %1").arg(resourcePath));
        m_loadedCount++;
        if (m_loadedCount >= m_totalCount) emit allGifsLoaded();
        return;
    }

    // 判断是否为静态图片（PNG/JPG）
    bool isStatic = resourcePath.endsWith(".png", Qt::CaseInsensitive)
                 || resourcePath.endsWith(".jpg", Qt::CaseInsensitive)
                 || resourcePath.endsWith(".jpeg", Qt::CaseInsensitive);

    if (isStatic) {
        // 加载静态图片
        QPixmap pixmap(resourcePath);
        if (!pixmap.isNull()) {
            m_staticImages[state] = pixmap;
            Logger::instance()->info("GifResourceCache",
                QString("静态图片已加载: %1 (%2x%3)")
                    .arg(Animation::stateName(state))
                    .arg(pixmap.width()).arg(pixmap.height()));
        } else {
            Logger::instance()->error("GifResourceCache",
                QString("静态图片加载失败: %1").arg(resourcePath));
        }
    } else {
        // 加载GIF动画
        QMovie *movie = new QMovie(resourcePath, QByteArray(), this);
        movie->setCacheMode(QMovie::CacheNone);

        if (movie->isValid() && movie->frameCount() > 0) {
            m_cache[state] = movie;
            Logger::instance()->info("GifResourceCache",
                QString("GIF已加载: %1 (%2帧)")
                    .arg(Animation::stateName(state))
                    .arg(movie->frameCount()));
        } else {
            Logger::instance()->error("GifResourceCache",
                QString("GIF加载失败: %1").arg(resourcePath));
            delete movie;
        }
    }

    m_loadedCount++;
    if (m_loadedCount >= m_totalCount) {
        Logger::instance()->info("GifResourceCache", "所有资源加载完成");
        emit allGifsLoaded();
    }
}

QMovie* GifResourceCache::getMovie(Animation::State state)
{
    if (m_cache.contains(state)) {
        return m_cache[state];
    }
    return nullptr;
}

QPixmap GifResourceCache::getPixmap(Animation::State state) const
{
    return m_staticImages.value(state, QPixmap());
}

bool GifResourceCache::isStaticImage(Animation::State state) const
{
    return m_staticImages.contains(state);
}

bool GifResourceCache::isLoaded(Animation::State state) const
{
    return m_cache.contains(state) || m_staticImages.contains(state);
}
