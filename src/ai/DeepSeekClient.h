#ifndef DEEPSEEKCLIENT_H
#define DEEPSEEKCLIENT_H

#include "OpenAICompatibleClient.h"

/**
 * @brief DeepSeek AI客户端
 *
 * 继承OpenAICompatibleClient，设置DeepSeek专用的默认配置。
 * OOP知识点：继承重写，override关键字
 */
class DeepSeekClient : public OpenAICompatibleClient
{
    Q_OBJECT

public:
    explicit DeepSeekClient(QObject *parent = nullptr);
    ~DeepSeekClient() override;

    QString providerName() const override;
};

#endif // DEEPSEEKCLIENT_H
