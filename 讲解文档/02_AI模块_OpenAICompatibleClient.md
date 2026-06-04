# AI模块逐行讲解 — OpenAICompatibleClient 实现类

---

## 文件3：`src/ai/OpenAICompatibleClient.h`（头文件）

---

### 第1-2行：头文件保护

```cpp
#ifndef OPENAICOMPATIBLECLIENT_H
#define OPENAICOMPATIBLECLIENT_H
```

防止重复包含。

---

### 第4-5行：引入依赖

```cpp
#include "AIClient.h"       // 父类的头文件
#include <QNetworkReply>     // 网络响应类
```

继承AIClient，所以要 `#include "AIClient.h"`。

---

### 第17行：类声明

```cpp
class OpenAICompatibleClient : public AIClient
```

**继承 AIClient**，意味着：
- 拥有 AIClient 的所有 protected 成员（m_networkManager、m_systemPrompt 等）
- 必须实现 AIClient 的4个纯虚函数（sendMessage、setApiKey、modelName、providerName）
- 可以覆盖 AIClient 的虚函数（sendToolResult、clearHistory 等）

---

### 第22-23行：构造和析构

```cpp
explicit OpenAICompatibleClient(QObject *parent = nullptr);
~OpenAICompatibleClient() override;
```

- `override` — 明确表示这是覆盖父类的虚函数

---

### 第26-29行：实现纯虚函数

```cpp
void sendMessage(const QString &message) override;
void setApiKey(const QString &apiKey) override;
QString modelName() const override;
QString providerName() const override;
```

这4个函数在 AIClient.h 里声明为 `= 0`（纯虚函数），这里用 `override` 表示要提供具体实现。

---

### 第32-36行：自己的配置方法

```cpp
void setBaseUrl(const QString &url);   // 设置API地址
void setModel(const QString &model);   // 设置模型名
void setTimeout(int msec);             // 设置超时
void setTemperature(double temp);      // 设置温度（创造性，0-1）
void setMaxTokens(int tokens);         // 设置最大生成长度
```

这些是 OpenAICompatibleClient **独有的方法**，AIClient 没有。

- `temperature` — 控制AI回复的随机性。0=最确定，1=最随机。0.7是比较平衡的值
- `maxTokens` — AI最多生成多少个token（约1.5个汉字）

---

### 第39行：覆盖 sendToolResult

```cpp
void sendToolResult(const QString &toolCallId, const QString &result) override;
```

覆盖父类的空实现，真正发送工具调用结果。

---

### 第47-53行：可重写的虚函数

```cpp
virtual QJsonObject buildRequestBody();              // 构建请求体
virtual QString parseReply(const QByteArray &responseData);  // 解析响应
```

这两个函数是 **protected 的虚函数**，子类（DeepSeekClient）可以覆盖来修改请求或响应的处理方式。

---

### 第56行：protected slot

```cpp
protected slots:
    void onReplyFinished(QNetworkReply *reply);
```

**槽函数**，当HTTP请求完成时自动调用。`protected slots` 表示子类也能访问。

---

### 第59-67行：protected 成员

```cpp
protected:
    QJsonArray buildToolsDefinition();  // 构建工具定义

    QString m_apiKey;       // API密钥
    QString m_baseUrl;      // API基础URL
    QString m_model;        // 模型名称
    int m_timeoutMsec;      // 超时时间
    double m_temperature;   // 温度参数
    int m_maxTokens;        // 最大生成token数
```

---

## 文件4：`src/ai/OpenAICompatibleClient.cpp`（实现文件）

这是AI模块最核心的文件，实现了和AI服务通信的全部逻辑。

---

### 第1-8行：引入依赖

```cpp
#include "OpenAICompatibleClient.h"
#include "Logger.h"
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QTimer>
```

---

### 第10-18行：构造函数

```cpp
OpenAICompatibleClient::OpenAICompatibleClient(QObject *parent)
    : AIClient(parent)                    // 调用父类AIClient的构造函数
    , m_timeoutMsec(30000)                // 默认超时30秒
    , m_temperature(0.7)                  // 默认温度0.7
    , m_maxTokens(1000)                   // 默认最多1000 token
{
    // 连接网络管理器的finished信号到onReplyFinished槽
    connect(m_networkManager, &QNetworkAccessManager::finished,
            this, &OpenAICompatibleClient::onReplyFinished);
}
```

**关键连接**：`m_networkManager->finished` 信号 → `onReplyFinished` 槽

意思是：当任何一个HTTP请求完成时，自动调用 `onReplyFinished` 处理响应。

注意：`m_networkManager` 是在父类 AIClient 的构造函数里创建的，这里直接用。

---

### 第24-56行：sendMessage（核心方法）

```cpp
void OpenAICompatibleClient::sendMessage(const QString &message)
{
    // 第1步：检查配置
    if (m_apiKey.isEmpty()) {
        emit errorOccurred("API Key未设置，请在设置中配置");
        return;
    }
    if (m_baseUrl.isEmpty()) {
        emit errorOccurred("API地址未设置");
        return;
    }

    // 第2步：通知"请求开始了"
    emit requestStarted();

    // 第3步：把用户消息加入历史
    addMessageToHistory("user", message);

    // 第4步：构建HTTP请求
    QString url = m_baseUrl + "/chat/completions";
    // 例如：https://api.deepseek.com/v1/chat/completions

    QNetworkRequest request{QUrl(url)};
    request.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    request.setRawHeader("Authorization", ("Bearer " + m_apiKey).toUtf8());
    // 设置请求头：
    // Content-Type: application/json
    // Authorization: Bearer sk-xxx

    // 第5步：构建请求体
    QJsonObject body = buildRequestBody();
    QJsonDocument doc(body);

    // 第6步：发送POST请求（异步，不会阻塞）
    m_networkManager->post(request, doc.toJson(QJsonDocument::Compact));
}
```

**异步**：`post()` 发出请求后立即返回，不等响应。响应回来时会触发 `onReplyFinished` 槽。

---

### 第58-96行：简单的getter/setter

```cpp
void OpenAICompatibleClient::setApiKey(const QString &apiKey) { m_apiKey = apiKey; }
QString OpenAICompatibleClient::modelName() const { return m_model; }
QString OpenAICompatibleClient::providerName() const { return "OpenAI-Compatible"; }
void OpenAICompatibleClient::setBaseUrl(const QString &url) { m_baseUrl = url; }
void OpenAICompatibleClient::setModel(const QString &model) { m_model = model; }
void OpenAICompatibleClient::setTimeout(int msec) { m_timeoutMsec = msec; }
void OpenAICompatibleClient::setTemperature(double temp) { m_temperature = temp; }
void OpenAICompatibleClient::setMaxTokens(int tokens) { m_maxTokens = tokens; }
```

都是简单的赋值，没有复杂逻辑。

---

### 第98-129行：buildRequestBody（构建请求体）

```cpp
QJsonObject OpenAICompatibleClient::buildRequestBody()
{
    QJsonObject body;
    body["model"] = m_model;           // "deepseek-chat"
    body["temperature"] = m_temperature; // 0.7
    body["max_tokens"] = m_maxTokens;    // 1000

    // 构建消息数组
    QJsonArray messages;

    // 第1条：系统提示词（AI的人设）
    if (!m_systemPrompt.isEmpty()) {
        QJsonObject sysMsg;
        sysMsg["role"] = "system";
        sysMsg["content"] = m_systemPrompt;
        messages.append(sysMsg);
    }

    // 后续：历史消息（用户和AI的对话）
    for (int i = 0; i < m_messageHistory.size(); ++i) {
        messages.append(m_messageHistory[i].toObject());
    }

    body["messages"] = messages;

    // 添加工具定义（告诉AI它可以调用哪些函数）
    QJsonArray tools = buildToolsDefinition();
    if (!tools.isEmpty()) {
        body["tools"] = tools;
    }

    return body;
}
```

**最终发送给AI的JSON长这样**：

```json
{
  "model": "deepseek-chat",
  "temperature": 0.7,
  "max_tokens": 1000,
  "messages": [
    {"role": "system", "content": "你是小悠..."},
    {"role": "user", "content": "你好"},
    {"role": "assistant", "content": "你好呀！(≧▽≦)"},
    {"role": "user", "content": "播放周杰伦的歌"}
  ],
  "tools": [
    {"type": "function", "function": {"name": "search_music", ...}},
    {"type": "function", "function": {"name": "query_weather", ...}}
  ]
}
```

---

### 第131-193行：buildToolsDefinition（构建工具定义）

```cpp
QJsonArray OpenAICompatibleClient::buildToolsDefinition()
{
    QJsonArray tools;

    // 工具1：search_music（搜索音乐）
    {
        QJsonObject tool;
        tool["type"] = "function";

        QJsonObject func;
        func["name"] = "search_music";  // 函数名
        func["description"] = "搜索并播放音乐...";  // 告诉AI什么时候用这个函数

        QJsonObject params;
        params["type"] = "object";

        QJsonObject props;
        QJsonObject keyword;
        keyword["type"] = "string";
        keyword["description"] = "搜索关键词";
        props["keyword"] = keyword;

        QJsonObject autoPlay;
        autoPlay["type"] = "boolean";
        autoPlay["description"] = "是否自动播放";
        props["auto_play"] = autoPlay;

        params["properties"] = props;
        params["required"] = QJsonArray{"keyword", "auto_play"};  // 必填参数

        func["parameters"] = params;
        tool["function"] = func;
        tools.append(tool);
    }

    // 工具2：query_weather（查询天气）
    {
        // 结构同上...
        func["name"] = "query_weather";
        func["description"] = "查询指定城市的天气...";
        // 参数：city（城市名）
    }

    return tools;
}
```

**作用**：告诉AI"你可以调用这两个函数"。AI看到后，如果用户说的话需要搜歌或查天气，就会返回 `tool_calls`。

---

### 第195-219行：parseReply（解析响应）

```cpp
QString OpenAICompatibleClient::parseReply(const QByteArray &responseData)
{
    // 把字节数据转成JSON
    QJsonDocument doc = QJsonDocument::fromJson(responseData);
    if (doc.isNull()) {
        return QString();  // 解析失败返回空
    }

    QJsonObject root = doc.object();

    // 检查是否有错误
    if (root.contains("error")) {
        return QString();
    }

    // 解析标准OpenAI响应格式
    // 响应结构：{ "choices": [{ "message": { "content": "回复内容" } }] }
    QJsonArray choices = root["choices"].toArray();
    if (choices.isEmpty()) {
        return QString();
    }

    QJsonObject firstChoice = choices[0].toObject();
    QJsonObject message = firstChoice["message"].toObject();
    return message["content"].toString();  // 返回AI的回复文本
}
```

---

### 第221-308行：onReplyFinished（处理响应 — 最重要的方法）

```cpp
void OpenAICompatibleClient::onReplyFinished(QNetworkReply *reply)
{
    reply->deleteLater();       // 用完后自动释放
    emit requestFinished();     // 通知"请求结束了"

    // ===== 第1步：检查网络错误 =====
    if (reply->error() != QNetworkReply::NoError) {
        int httpCode = reply->attribute(QNetworkRequest::HttpStatusCodeAttribute).toInt();
        QString errorMsg;

        // 尝试从响应体解析错误信息
        QByteArray data = reply->readAll();
        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (!doc.isNull() && doc.object().contains("error")) {
            errorMsg = doc.object()["error"].toObject()["message"].toString();
        }

        if (errorMsg.isEmpty()) {
            errorMsg = QString("网络错误 (HTTP %1): %2")
                           .arg(httpCode).arg(reply->errorString());
        }

        emit errorOccurred(errorMsg);  // 通知UI显示错误
        return;
    }

    // ===== 第2步：解析响应JSON =====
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

    // ===== 第3步：判断是工具调用还是普通回复 =====

    if (message.contains("tool_calls") && !message["tool_calls"].isNull()) {
        // ---- 情况A：AI要调用函数（Function Calling）----

        QJsonArray toolCalls = message["tool_calls"].toArray();

        // 把AI的tool_calls消息加入历史
        QJsonObject assistantMsg;
        assistantMsg["role"] = "assistant";
        assistantMsg["content"] = message["content"].isNull()
            ? QString("") : message["content"].toString();
        assistantMsg["tool_calls"] = toolCalls;
        m_messageHistory.append(assistantMsg);

        // 处理每个tool_call
        for (int i = 0; i < toolCalls.size(); ++i) {
            QJsonObject toolCall = toolCalls[i].toObject();
            QString id = toolCall["id"].toString();           // "call_123"
            QJsonObject function = toolCall["function"].toObject();
            QString funcName = function["name"].toString();   // "search_music"
            QJsonObject args = QJsonDocument::fromJson(
                function["arguments"].toString().toUtf8()).object();
            // args = {"keyword": "周杰伦", "auto_play": true}

            emit functionCallRequested(funcName, args, id);
            // 通知FunctionCallHandler去执行
        }
        return;
    }

    // ---- 情况B：普通文本回复 ----
    QString content = message["content"].toString();
    if (content.isEmpty()) {
        emit errorOccurred("AI响应为空或解析失败");
        return;
    }

    // 把AI回复加入历史
    addMessageToHistory("assistant", content);

    // 通知UI显示回复
    emit replyReceived(content);
}
```

**这个方法是整个AI通信的核心**，处理两种情况：

```
AI响应
  ├── 包含 tool_calls → emit functionCallRequested → FunctionCallHandler处理
  └── 普通文本 → emit replyReceived → UI显示
```

---

### 第310-334行：sendToolResult（发送工具结果）

```cpp
void OpenAICompatibleClient::sendToolResult(const QString &toolCallId, const QString &result)
{
    // 第1步：把工具结果加入历史
    QJsonObject toolMsg;
    toolMsg["role"] = "tool";                    // 角色是"tool"
    toolMsg["tool_call_id"] = toolCallId;        // 对应哪次调用
    toolMsg["content"] = result;                 // 工具执行结果
    m_messageHistory.append(toolMsg);

    // 第2步：再次请求AI，让它根据工具结果生成最终回复
    emit requestStarted();

    QString url = m_baseUrl + "/chat/completions";
    QNetworkRequest req{QUrl(url)};
    req.setHeader(QNetworkRequest::ContentTypeHeader, "application/json");
    req.setRawHeader("Authorization", ("Bearer " + m_apiKey).toUtf8());

    QJsonObject body = buildRequestBody();
    // 此时 messages 数组包含：
    // [system, user, assistant(tool_calls), tool(结果)]
    // AI看到工具结果后，会生成最终回复

    m_networkManager->post(req, doc.toJson(QJsonDocument::Compact));
}
```

**完整流程**：
```
第1次请求: 用户说"播放周杰伦" → AI回复 tool_calls: search_music("周杰伦")
    ↓
执行搜索，拿到5首歌
    ↓
sendToolResult: 把5首歌的结果加入历史，再次请求AI
    ↓
第2次请求: AI看到历史中有搜索结果 → 生成最终回复"好的，找到了5首歌~"
    ↓
onReplyFinished → emit replyReceived → UI显示
```

---

## 总结

| 方法 | 作用 |
|------|------|
| sendMessage | 发送用户消息给AI |
| buildRequestBody | 构建JSON请求体（消息历史+工具定义） |
| buildToolsDefinition | 定义AI可以调用的函数（search_music、query_weather） |
| onReplyFinished | 处理AI响应（区分工具调用和普通回复） |
| sendToolResult | 把工具执行结果发回给AI，让AI生成最终回复 |

**核心流程**：
```
sendMessage → HTTP POST → AI处理 → onReplyFinished
  ├── tool_calls → emit functionCallRequested → 执行工具 → sendToolResult → 再次请求AI
  └── 普通回复 → emit replyReceived → UI显示
```
