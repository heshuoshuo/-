#include "STTServiceFactory.h"
#include "STTService.h"
#include "BaiduSTTService.h"
#include "MockSTTService.h"
#include "Logger.h"

STTService* STTServiceFactory::createService(const QString &provider,
                                             QObject *parent)
{
    STTService *service = nullptr;

    if (provider == "Mock") {
        service = new MockSTTService(parent);
        Logger::instance()->info("STTServiceFactory", "创建模拟语音识别服务");
    } else {
        // 默认使用百度语音识别
        service = new BaiduSTTService(parent);
        Logger::instance()->info("STTServiceFactory", "创建百度语音识别服务");
    }

    return service;
}

QStringList STTServiceFactory::supportedProviders()
{
    return {"Baidu", "Mock"};
}
