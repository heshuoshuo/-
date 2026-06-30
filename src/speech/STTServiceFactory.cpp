#include "STTServiceFactory.h"
#include "STTService.h"
#include "SuolSTTService.h"
#include "Logger.h"

STTService* STTServiceFactory::createService(const QString &provider,
                                             QObject *parent)
{
    Q_UNUSED(provider);

    STTService *service = new SuolSTTService(parent);
    Logger::instance()->info("STTServiceFactory", "创建搜了语音识别服务");

    return service;
}

QStringList STTServiceFactory::supportedProviders()
{
    return {"Suol"};
}
