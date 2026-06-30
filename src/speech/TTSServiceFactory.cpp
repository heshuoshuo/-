#include "TTSServiceFactory.h"
#include "TTSService.h"
#include "SuolTTSService.h"
#include "Logger.h"

TTSService* TTSServiceFactory::createProvider(const QString &provider,
                                                QObject *parent)
{
    TTSService *ttsProvider = nullptr;

    if (provider == "Suol") {
        ttsProvider = new SuolTTSService(parent);
        Logger::instance()->info("TTSServiceFactory", "创建搜了TTS服务");
    } else {
        Logger::instance()->warning("TTSServiceFactory",
                                   QString("不支持的TTS服务商: %1").arg(provider));
    }

    return ttsProvider;
}

QStringList TTSServiceFactory::supportedProviders()
{
    return {"Suol"};
}
