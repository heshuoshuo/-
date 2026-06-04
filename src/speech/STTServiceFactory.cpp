#include "STTServiceFactory.h"
#include "STTService.h"
#include "BaiduSTTService.h"
#include "Logger.h"

STTService* STTServiceFactory::createService(const QString &provider,
                                             QObject *parent)
{
    Q_UNUSED(provider);

    // 默认使用百度语音识别
    STTService *service = new BaiduSTTService(parent);
    Logger::instance()->info("STTServiceFactory", "创建百度语音识别服务");

    return service;
}

QStringList STTServiceFactory::supportedProviders()
{
    return {"Baidu"};
}
