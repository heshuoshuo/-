#include "STTServiceFactory.h"
#include "STTService.h"
#include "SuolSTTService.h"
#include "Logger.h"

STTService* STTServiceFactory::createService(const QString &provider,
                                             QObject *parent)
{
    STTService *service = nullptr;

    if (provider == "Suol") {
        service = new SuolSTTService(parent);
        Logger::instance()->info("STTServiceFactory", "创建搜了语音识别服务");
    } else {
        Logger::instance()->warning("STTServiceFactory",
                                   QString("不支持的STT服务商: %1").arg(provider));
    }

    return service;
}

QStringList STTServiceFactory::supportedProviders()
{
    return {"Suol"};
}
