#include "AIClientFactory.h"
#include "AIClient.h"
#include "DeepSeekClient.h"
#include "OpenAICompatibleClient.h"
#include "AppConfig.h"
#include "Logger.h"

AIClientFactory::AIClientFactory(QObject *parent)
    : QObject(parent)
{
}

AIClient* AIClientFactory::createClient(const QString &provider, QObject *parent)
{
    AIClient *client = nullptr;

    if (provider == "DeepSeek") {
        client = new DeepSeekClient(parent);
    } else {
        // 默认创建OpenAI兼容客户端
        client = new OpenAICompatibleClient(parent);
    }

    // 从配置加载设置
    AppConfig *config = AppConfig::instance();
    client->setApiKey(config->aiApiKey());

    OpenAICompatibleClient *oaClient = qobject_cast<OpenAICompatibleClient*>(client);
    if (oaClient) {
        oaClient->setBaseUrl(config->aiBaseUrl());
        oaClient->setModel(config->aiModelName());
    }

    Logger::instance()->info("AIClientFactory",
        QString("已创建 %1 客户端, 模型: %2").arg(provider, client->modelName()));

    return client;
}

QStringList AIClientFactory::supportedProviders()
{
    return {"DeepSeek", "Custom OpenAI-Compatible"};
}
