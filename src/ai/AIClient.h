#ifndef AICLIENT_H
#define AICLIENT_H

#include <QObject>
#include <QNetworkAccessManager>
#include <QJsonObject>
#include <QJsonArray>

/**
 * @brief AI客户端抽象基类
 *
 * 定义AI服务的通用接口，采用纯虚函数实现多态。
 * 子类必须实现 sendMessage、setApiKey、modelName、providerName。
 *
 * OOP知识点：
 * - 纯虚函数定义接口（多态）
 * - protected成员供子类访问（封装）
 * - 继承QObject获得信号槽机制（继承）
 */
class AIClient : public QObject
{
    Q_OBJECT

public:
    explicit AIClient(QObject *parent = nullptr);
    virtual ~AIClient();

    // === 纯虚函数 - 子类必须实现 ===

    /// @brief 发送消息给AI并触发回复
    /// @param message 用户输入的消息文本
    virtual void sendMessage(const QString &message) = 0;

    /// @brief 设置API密钥
    /// @param apiKey 服务商提供的API密钥
    virtual void setApiKey(const QString &apiKey) = 0;

    /// @brief 获取当前使用的模型名称
    /// @return 模型标识字符串
    virtual QString modelName() const = 0;

    /// @brief 获取服务商名称
    /// @return 服务商标识（如"DeepSeek"、"OpenAI"）
    virtual QString providerName() const = 0;

    // === 虚函数 - 提供默认实现 ===

    /// @brief 设置系统提示词，定义AI角色和行为
    /// @param prompt 系统提示词文本
    virtual void setSystemPrompt(const QString &prompt);

    /// @brief 清空对话历史
    virtual void clearHistory();

    /// @brief 设置最大历史token数，超出时自动裁剪早期消息
    /// @param tokens token上限
    virtual void setMaxHistoryTokens(int tokens);

    /// @brief 发送工具调用结果给AI（Function Calling协议）
    /// @param toolCallId 工具调用的唯一标识
    /// @param result 工具执行结果的JSON字符串
    virtual void sendToolResult(const QString &toolCallId, const QString &result);

signals:
    /// 收到AI回复
    void replyReceived(const QString &reply);

    /// 发生错误
    void errorOccurred(const QString &error);

    /// 请求开始
    void requestStarted();

    /// 请求结束
    void requestFinished();

    /// AI请求调用函数（Function Calling）
    void functionCallRequested(const QString &functionName, const QJsonObject &arguments, const QString &toolCallId);

protected:
    /// 向消息历史添加一条消息
    void addMessageToHistory(const QString &role, const QString &content);

    QNetworkAccessManager *m_networkManager;  ///< 网络管理器
    QString m_systemPrompt;                   ///< 系统提示词
    QJsonArray m_messageHistory;              ///< 消息历史
    int m_maxHistoryTokens;                   ///< 最大历史token数
};

#endif // AICLIENT_H
