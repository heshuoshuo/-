#include "TTSServiceFactory.h"
#include "TTSService.h"
#include "SuolTTSService.h"
#include "Logger.h"

TTSService* TTSServiceFactory::createProvider(const QString &provider,
                                                QObject *parent)
{
    Q_UNUSED(provider);

    // 默认使用搜了API（百度TTS）
    TTSService *ttsProvider = new SuolTTSService(parent);
    Logger::instance()->info("TTSServiceFactory", "创建搜了TTS服务");

    return ttsProvider;
}

QStringList TTSServiceFactory::supportedProviders()
{
    return {"Suol"};
}
