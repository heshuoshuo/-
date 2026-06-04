#include "MusicServiceFactory.h"
#include "MusicService.h"
#include "SuolMusicService.h"
#include "NeteaseMusicService.h"
#include "MockMusicService.h"
#include "Logger.h"

MusicService* MusicServiceFactory::createService(const QString &provider,
                                                  const QString &token,
                                                  QObject *parent)
{
    MusicService *service = nullptr;

    if (provider == "Netease") {
        service = new NeteaseMusicService(parent);
        Logger::instance()->info("MusicServiceFactory", "创建网易云音乐服务");
    } else if (provider == "Mock") {
        service = new MockMusicService(parent);
        Logger::instance()->info("MusicServiceFactory", "创建模拟音乐服务");
    } else {
        // 默认使用QQ音乐（搜了API）
        service = new SuolMusicService(token, parent);
        Logger::instance()->info("MusicServiceFactory", "创建QQ音乐服务");
    }

    return service;
}

QStringList MusicServiceFactory::supportedProviders()
{
    return {"QQ", "Netease", "Mock"};
}
