#include "TTSProviderFactory.h"
#include "TTSProvider.h"
#include "SuolTTSProvider.h"
#include "MockTTSProvider.h"
#include "Logger.h"

TTSProvider* TTSProviderFactory::createProvider(const QString &provider,
                                                QObject *parent)
{
    TTSProvider *ttsProvider = nullptr;

    if (provider == "Mock") {
        ttsProvider = new MockTTSProvider(parent);
        Logger::instance()->info("TTSProviderFactory", "创建模拟TTS服务");
    } else {
        // 默认使用搜了API（百度TTS）
        ttsProvider = new SuolTTSProvider(parent);
        Logger::instance()->info("TTSProviderFactory", "创建搜了TTS服务");
    }

    return ttsProvider;
}

QStringList TTSProviderFactory::supportedProviders()
{
    return {"Suol", "Mock"};
}
