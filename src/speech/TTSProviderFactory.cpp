#include "TTSProviderFactory.h"
#include "TTSProvider.h"
#include "SuolTTSProvider.h"
#include "Logger.h"

TTSProvider* TTSProviderFactory::createProvider(const QString &provider,
                                                QObject *parent)
{
    Q_UNUSED(provider);

    // 默认使用搜了API（百度TTS）
    TTSProvider *ttsProvider = new SuolTTSProvider(parent);
    Logger::instance()->info("TTSProviderFactory", "创建搜了TTS服务");

    return ttsProvider;
}

QStringList TTSProviderFactory::supportedProviders()
{
    return {"Suol"};
}
