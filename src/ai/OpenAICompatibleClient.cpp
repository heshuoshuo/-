#include "OpenAICompatibleClient.h"
#include "Logger.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QTimer>

OpenAICompatibleClient::OpenAICompatibleClient(QObject *parent)
    : AIClient(parent)
    , m_timeoutMsec(30000)
    , m_temperature(0.7)
    , m_maxTokens(1000)
{
    connect(m_networkManager, &QNetworkAccessManager::finished,
            this, &OpenAICompatibleClient::onReplyFinished);
}

OpenAICompatibleClient::~OpenAICompatibleClient()
{
}

void OpenAICompatibleClient::sendMessage(const QString &message)
{
    if (m_apiKey.isEmpty()) {
        emit errorOccurred("API Key未设置，请在设置中配置");
        return;
    }

    if (m_baseUrl.isEmpty()) {
        emit errorOccurred("API地址未设置");
        return;
    }

    emit requestStarted();

    // 清理历史中悬空的 tool_calls（没有对应 tool result 的）
    cleanupDanglingToolCalls();

    // 添加用户消息到历史
    addMessageToHistory("user", message);

    // 构建HTTP请求
    QString url = m_baseUrl + "/chat/completions";
    QNetworkRequest request{QUrl(url)};
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", ("Bearer " + m_apiKey).toUtf8());

    // 构建请求体
    QJsonObject body = buildRequestBody();
    QJsonDocument doc(body);

    Logger::instance()->info("AIClient",
        QString("发送请求到 %1, 模型: %2").arg(url, m_model));

    // 发送异步请求
    m_networkManager->post(request, doc.toJson(QJsonDocument::Compact));
}

void OpenAICompatibleClient::setApiKey(const QString &apiKey)
{
    m_apiKey = apiKey;
}

QString OpenAICompatibleClient::modelName() const
{
    return m_model;
}

QString OpenAICompatibleClient::providerName() const
{
    return "OpenAI-Compatible";
}

void OpenAICompatibleClient::setBaseUrl(const QString &url)
{
    m_baseUrl = url;
}

void OpenAICompatibleClient::setModel(const QString &model)
{
    m_model = model;
}

void OpenAICompatibleClient::setTimeout(int msec)
{
    m_timeoutMsec = msec;
}

void OpenAICompatibleClient::setTemperature(double temp)
{
    m_temperature = temp;
}

void OpenAICompatibleClient::setMaxTokens(int tokens)
{
    m_maxTokens = tokens;
}

QJsonObject OpenAICompatibleClient::buildRequestBody()
{
    QJsonObject body;
    body["model"] = m_model;
    body["temperature"] = m_temperature;
    body["max_tokens"] = m_maxTokens;

    // 构建消息数组（含系统提示词）
    QJsonArray messages;

    if (!m_systemPrompt.isEmpty()) {
        QJsonObject sysMsg;
        sysMsg["role"] = "system";
        sysMsg["content"] = m_systemPrompt;
        messages.append(sysMsg);
    }

    // 添加历史消息
    for (int i = 0; i < m_messageHistory.size(); ++i) {
        messages.append(m_messageHistory[i].toObject());
    }

    body["messages"] = messages;

    // 添加工具定义（Function Calling）
    QJsonArray tools = buildToolsDefinition();
    if (!tools.isEmpty()) {
        body["tools"] = tools;
    }

    return body;
}

QJsonArray OpenAICompatibleClient::buildToolsDefinition()
{
    QJsonArray tools;

    // search_music: 搜索音乐
    {
        QJsonObject tool;
        tool["type"] = "function";

        QJsonObject func;
        func["name"] = "search_music";
        func["description"] = "搜索并播放音乐。当用户想要播放音乐、搜索歌曲、听歌时调用此函数。如果用户说'播放''我想听''放一首'等表示要听歌，auto_play设为true；如果只是搜索，设为false。";

        QJsonObject params;
        params["type"] = "object";

        QJsonObject props;
        QJsonObject keyword;
        keyword["type"] = "string";
        keyword["description"] = "搜索关键词，如歌曲名、歌手名";
        props["keyword"] = keyword;

        QJsonObject autoPlay;
        autoPlay["type"] = "boolean";
        autoPlay["description"] = "是否自动播放第一首搜索结果。用户想听歌时设为true，仅搜索时设为false";
        props["auto_play"] = autoPlay;

        params["properties"] = props;
        params["required"] = QJsonArray{"keyword", "auto_play"};

        func["parameters"] = params;
        tool["function"] = func;
        tools.append(tool);
    }

    // query_weather: 查询天气
    {
        QJsonObject tool;
        tool["type"] = "function";

        QJsonObject func;
        func["name"] = "query_weather";
        func["description"] = "查询指定城市的天气。当用户询问某地天气时调用。必须从用户消息中提取城市名作为city参数。如果用户没说城市，就问用户想查哪个城市。";

        QJsonObject params;
        params["type"] = "object";

        QJsonObject props;
        QJsonObject city;
        city["type"] = "string";
        city["description"] = "城市名称，如北京、上海、深圳";
        props["city"] = city;

        params["properties"] = props;
        params["required"] = QJsonArray{"city"};

        func["parameters"] = params;
        tool["function"] = func;
        tools.append(tool);
    }

    return tools;
}

QString OpenAICompatibleClient::parseReply(const QByteArray &responseData)
{
    QJsonDocument doc = QJsonDocument::fromJson(responseData);
    if (doc.isNull()) {
        return QString();
    }

    QJsonObject root = doc.object();

    // 检查是否有错误
    if (root.contains("error")) {
        QJsonObject error = root["error"].toObject();
        return QString();  // 错误在onReplyFinished中处理
    }

    // 解析标准OpenAI响应格式
    QJsonArray choices = root["choices"].toArray();
    if (choices.isEmpty()) {
        return QString();
    }

    QJsonObject firstChoice = choices[0].toObject();
    QJsonObject message = firstChoice["message"].toObject();
    return message["content"].toString();
}

void OpenAICompatibleClient::onReplyFinished(QNetworkReply *reply)
{
    reply->deleteLater();
    emit requestFinished();

    if (reply->error() != QNetworkReply::NoError) {
        int httpCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        QString errorMsg;

        // 尝试解析错误响应
        QByteArray data = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (!doc.isNull() && doc.object().contains("error")) {
            errorMsg = doc.object()["error"].toObject()["message"].toString();
        }

        if (errorMsg.isEmpty()) {
            errorMsg = QString("网络错误 (HTTP %1): %2")
                           .arg(httpCode)
                           .arg(reply->errorString());
        }

        Logger::instance()->error("AIClient", errorMsg);
        emit errorOccurred(errorMsg);
        return;
    }

    // 解析响应
    QByteArray data = reply->readAll();
    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (doc.isNull()) {
        emit errorOccurred("AI响应解析失败");
        return;
    }

    QJsonObject root = doc.object();
    QJsonArray choices = root["choices"].toArray();
    if (choices.isEmpty()) {
        emit errorOccurred("AI响应为空");
        return;
    }

    QJsonObject firstChoice = choices[0].toObject();
    QJsonObject message = firstChoice["message"].toObject();

    // 检查是否有 tool_calls（Function Calling）
    if (message.contains("tool_calls") && !message["tool_calls"].isNull()) {
        QJsonArray toolCalls = message["tool_calls"].toArray();

        // 将助手的tool_calls消息添加到历史
        QJsonObject assistantMsg;
        assistantMsg["role"] = "assistant";
        assistantMsg["content"] = message["content"].isNull()
            ? QString("") : message["content"].toString();
        assistantMsg["tool_calls"] = toolCalls;
        m_messageHistory.append(assistantMsg);

        // 处理每个tool_call
        for (int i = 0; i < toolCalls.size(); ++i) {
            QJsonObject toolCall = toolCalls[i].toObject();
            QString id = toolCall["id"].toString();
            QJsonObject function = toolCall["function"].toObject();
            QString funcName = function["name"].toString();
            QJsonObject args = QJsonDocument::fromJson(function["arguments"].toString().toUtf8()).object();

            Logger::instance()->info("AIClient",
                QString("Function Calling: %1, id: %2").arg(funcName, id));

            emit functionCallRequested(funcName, args, id);
        }
        return;
    }

    // 普通文本回复
    QString content = message["content"].toString();
    if (content.isEmpty()) {
        emit errorOccurred("AI响应为空或解析失败");
        return;
    }

    // 添加助手回复到历史
    addMessageToHistory("assistant", content);

    Logger::instance()->info("AIClient",
        QString("收到回复，长度: %1 字符").arg(content.length()));

    emit replyReceived(content);
}

void OpenAICompatibleClient::sendToolResult(const QString &toolCallId, const QString &result)
{
    // 将工具结果添加到历史
    QJsonObject toolMsg;
    toolMsg["role"] = "tool";
    toolMsg["tool_call_id"] = toolCallId;
    toolMsg["content"] = result;
    m_messageHistory.append(toolMsg);

    // 继续请求，让LLM根据工具结果生成最终回复
    emit requestStarted();

    QString url = m_baseUrl + "/chat/completions";
    QNetworkRequest req{QUrl(url)};
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    req.setRawHeader("Authorization", ("Bearer " + m_apiKey).toUtf8());

    QJsonObject body = buildRequestBody();
    QJsonDocument doc(body);

    Logger::instance()->info("AIClient",
        QString("发送工具结果，tool_call_id: %1").arg(toolCallId));

    m_networkManager->post(req, doc.toJson(QJsonDocument::Compact));
}

void OpenAICompatibleClient::cleanupDanglingToolCalls()
{
    // 从后往前扫描，找到最后一个 assistant tool_calls 消息
    // 检查它后面是否有对应的 tool result，没有就删除
    for (int i = m_messageHistory.size() - 1; i >= 0; --i) {
        QJsonObject msg = m_messageHistory[i].toObject();
        if (msg["role"].toString() == "assistant" && msg.contains("tool_calls")) {
            // 这是一个 tool_calls 消息，检查后面有没有 tool result
            bool hasResult = false;
            QJsonArray toolCalls = msg["tool_calls"].toArray();
            for (int j = i + 1; j < m_messageHistory.size(); ++j) {
                QJsonObject laterMsg = m_messageHistory[j].toObject();
                if (laterMsg["role"].toString() == "tool") {
                    hasResult = true;
                    break;
                }
                // 如果后面是 user 或 assistant（非tool），说明结果缺失
                if (laterMsg["role"].toString() == "user" ||
                    (laterMsg["role"].toString() == "assistant" && !laterMsg.contains("tool_calls"))) {
                    break;
                }
            }
            if (!hasResult) {
                Logger::instance()->warning("AIClient",
                    QString("清理悬空的 tool_calls 消息 (index: %1)").arg(i));
                m_messageHistory.removeAt(i);
            }
            break; // 只检查最后一个 tool_calls
        }
    }
}
