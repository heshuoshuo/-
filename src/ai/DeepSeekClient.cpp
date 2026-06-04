#include "DeepSeekClient.h"

DeepSeekClient::DeepSeekClient(QObject *parent)
    : OpenAICompatibleClient(parent)
{
    // 设置DeepSeek专用默认值
    setBaseUrl("https://api.deepseek.com/v1");
    setModel("deepseek-chat");
}

DeepSeekClient::~DeepSeekClient()
{
}

QString DeepSeekClient::providerName() const
{
    return "DeepSeek";
}
