#ifndef OPENAICOMPATIBLECLIENT_H
#define OPENAICOMPATIBLECLIENT_H

#include "AIClient.h"
#include <QNetworkReply>

/**
 * @brief OpenAI兼容协议客户端
 *
 * 实现OpenAI的 /v1/chat/completions 接口协议。
 * 兼容所有遵循此协议的AI服务（DeepSeek、OpenAI等）。
 *
 * OOP知识点：
 * - 继承AIClient并实现纯虚函数
 * - 提供可被子类重写的虚函数（buildRequestBody, parseReply）
 */
class OpenAICompatibleClient : public AIClient
{
    Q_OBJECT

public:
    explicit OpenAICompatibleClient(QObject *parent = nullptr);
    ~OpenAICompatibleClient() override;

    // === 实现AIClient的纯虚函数 ===
    void sendMessage(const QString &message) override;
    void setApiKey(const QString &apiKey) override;
    QString modelName() const override;
    QString providerName() const override;

    // === 配置方法 ===
    void setBaseUrl(const QString &url);
    void setModel(const QString &model);
    void setTimeout(int msec);
    void setTemperature(double temp);
    void setMaxTokens(int tokens);

    // === Function Calling ===
    void sendToolResult(const QString &toolCallId, const QString &result) override;

    // === 可重写的虚函数 ===

    /**
     * @brief 构建请求体
     * 子类可重写以添加特殊参数
     */
    virtual QJsonObject buildRequestBody();

    /**
     * @brief 解析响应
     * 子类可重写以处理特殊响应格式
     */
    virtual QString parseReply(const QByteArray &responseData);

protected slots:
    void onReplyFinished(QNetworkReply *reply);

protected:
    /// 构建工具定义（Function Calling）
    QJsonArray buildToolsDefinition();

    /// 清理历史中悬空的 tool_calls 消息（没有对应 tool result 的）
    void cleanupDanglingToolCalls();

    QString m_apiKey;       ///< API密钥
    QString m_baseUrl;      ///< API基础URL
    QString m_model;        ///< 模型名称
    int m_timeoutMsec;      ///< 超时时间
    double m_temperature;   ///< 温度参数
    int m_maxTokens;        ///< 最大生成token数
};

#endif // OPENAICOMPATIBLECLIENT_H
