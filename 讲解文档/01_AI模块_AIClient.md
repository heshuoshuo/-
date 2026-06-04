# AI模块逐行讲解 — AIClient 抽象基类

---

## 文件1：`src/ai/AIClient.h`（头文件）

头文件的作用：**声明这个类长什么样**，不写具体实现。

---

### 第1-3行：头文件保护

```cpp
#ifndef AICLIENT_H      // 如果没有定义过 AICLIENT_H
#define AICLIENT_H      // 就定义它

// ... 中间内容 ...

#endif // AICLIENT_H    // 结束
```

**作用**：防止这个文件被 `#include` 两次导致重复定义错误。

比如 `A.cpp` 和 `B.cpp` 都 `#include "AIClient.h"`，编译时会把 AIClient.h 的内容插入两遍。有了这个保护，第二遍插入时发现 `AICLIENT_H` 已经定义过了，就跳过。

---

### 第5-8行：引入依赖

```cpp
#include <QObject>                // Qt基类，提供信号槽
#include <QNetworkAccessManager>  // 网络请求管理器
#include <QJsonObject>            // JSON对象
#include <QJsonArray>             // JSON数组
```

**作用**：告诉编译器"我要用这些类"。`<>` 是Qt/标准库的头文件，`""` 是自己写的。

---

### 第9-19行：类注释

```cpp
/**
 * @brief AI客户端抽象基类
 *
 * 定义AI服务的通用接口，采用纯虚函数实现多态。
 * 子类必须实现 sendMessage、setApiKey、modelName、providerName。
 */
```

**作用**：Doxygen格式注释，`@brief` 是简要说明。生成文档时会用到。

---

### 第20-22行：类声明 + Q_OBJECT

```cpp
class AIClient : public QObject    // 继承QObject
{
    Q_OBJECT                        // Qt宏，启用信号槽
```

- `class AIClient : public QObject` — AIClient 继承 QObject，获得信号槽能力
- `Q_OBJECT` — 必须写的宏，让Qt的元对象系统识别这个类，没有它信号槽不工作

---

### 第24-26行：构造函数和析构函数

```cpp
public:
    explicit AIClient(QObject *parent = nullptr);  // 构造函数
    virtual ~AIClient();                            // 虚析构函数
```

- `explicit` — 防止隐式类型转换
- `QObject *parent = nullptr` — 父对象指针，默认为空。Qt的对象树：父对象销毁时自动销毁子对象
- `virtual ~AIClient()` — **虚析构函数**，通过父类指针删除子类对象时能正确调用子类析构函数

---

### 第28-44行：纯虚函数（= 0）

```cpp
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
```

**关键**：`= 0` 表示纯虚函数，这个类**不能直接实例化**（不能 `new AIClient()`），子类**必须**实现这4个方法。

- `virtual` — 虚函数，子类可以覆盖（override）
- `const` — 这个方法不会修改对象的状态
- `= 0` — 纯虚函数，没有实现体，子类必须提供实现

---

### 第46-62行：虚函数（有默认实现）

```cpp
    // === 虚函数 - 提供默认实现 ===

    virtual void setSystemPrompt(const QString &prompt);  // 设置系统提示词
    virtual void clearHistory();                           // 清空对话历史
    virtual void setMaxHistoryTokens(int tokens);          // 设置最大历史token数
    virtual void sendToolResult(const QString &toolCallId, const QString &result);  // 发送工具调用结果
```

这些函数**有默认实现**（在 .cpp 里），子类**可以不实现**，也可以覆盖。

- `setSystemPrompt` — 设置AI的角色设定（比如"你是小悠..."）
- `clearHistory` — 清空对话记录
- `setMaxHistoryTokens` — 历史消息太多时自动裁剪
- `sendToolResult` — Function Calling用，把工具执行结果发回给AI

---

### 第64-78行：信号（signals）

```cpp
signals:
    void replyReceived(const QString &reply);           // 收到AI回复
    void errorOccurred(const QString &error);           // 发生错误
    void requestStarted();                               // 请求开始
    void requestFinished();                              // 请求结束
    void functionCallRequested(                          // AI要调用函数
        const QString &functionName,                     //   函数名
        const QJsonObject &arguments,                    //   参数
        const QString &toolCallId);                      //   调用ID
```

**信号的作用**：当某个事件发生时，通知"关心这个事件的人"。

- `replyReceived` — AI生成完回复后发出，DigitalHuman收到后显示到UI
- `errorOccurred` — 出错时发出，UI显示错误提示
- `requestStarted/Finished` — 用于显示"正在思考..."的加载状态
- `functionCallRequested` — AI回复中包含 `tool_calls` 时发出，FunctionCallHandler收到后执行对应操作

**信号不需要我们写实现体**，Qt的 `moc` 工具会自动生成。

---

### 第80-87行：protected 成员

```cpp
protected:
    void addMessageToHistory(const QString &role, const QString &content);

    QNetworkAccessManager *m_networkManager;  // 网络管理器
    QString m_systemPrompt;                   // 系统提示词
    QJsonArray m_messageHistory;              // 消息历史
    int m_maxHistoryTokens;                   // 最大历史token数
```

**protected** — 子类可以访问，外部不能访问。

- `m_networkManager` — 发HTTP请求用的
- `m_systemPrompt` — AI的角色设定文本
- `m_messageHistory` — 存储所有对话记录（user和assistant的消息）
- `m_maxHistoryTokens` — 历史消息的token上限

---

## 文件2：`src/ai/AIClient.cpp`（实现文件）

实现文件的作用：**写具体的代码逻辑**。

---

### 第1-2行：引入依赖

```cpp
#include "AIClient.h"   // 自己的头文件
#include "Logger.h"     // 日志系统
```

每个 .cpp 文件都要 `#include` 自己的 .h 文件。

---

### 第4-43行：构造函数

```cpp
AIClient::AIClient(QObject *parent)
    : QObject(parent)                              // 调用父类QObject的构造函数
    , m_networkManager(new QNetworkAccessManager(this))  // 创建网络管理器
    , m_maxHistoryTokens(4000)                     // 默认4000 token上限
{
    m_systemPrompt = "你是小悠...";  // 设置默认的系统提示词
}
```

**初始化列表**（冒号后面的部分）：
- `QObject(parent)` — 调用父类构造函数
- `m_networkManager(new QNetworkAccessManager(this))` — 创建网络管理器，`this` 表示它的父对象是当前AIClient
- `m_maxHistoryTokens(4000)` — 设置默认值

**构造函数体**：
- 设置系统提示词（数字人"小悠"的人设）

---

### 第9-42行：系统提示词内容

```cpp
m_systemPrompt =
    "你是小悠，一个活泼可爱的小女孩..."
    "【性格】你天真活泼..."
    "【说话方式】语气天真可爱..."
    "【知识能力】你特别喜欢音乐..."
    "【能力边界】当用户想听歌时请调用search_music函数..."
    "【最重要的事】永远做最真实的自己...";
```

这是发给AI的"人设"，告诉AI：
- 你是谁（小悠，小女孩）
- 什么性格（活泼、调皮、善良）
- 怎么说话（用颜文字、短句、自然）
- 能做什么（搜音乐、查天气）
- 不能做什么（不做危险的事）

---

### 第45-47行：析构函数

```cpp
AIClient::~AIClient()
{
}
```

空的析构函数。因为 `m_networkManager` 的父对象是 `this`，Qt对象树会自动销毁它，不需要手动 `delete`。

---

### 第49-53行：setSystemPrompt

```cpp
void AIClient::setSystemPrompt(const QString &prompt)
{
    m_systemPrompt = prompt;  // 直接赋值
    Logger::instance()->info("AIClient", "系统提示词已更新");
}
```

简单赋值 + 写日志。

---

### 第55-59行：clearHistory

```cpp
void AIClient::clearHistory()
{
    m_messageHistory = QJsonArray();  // 用空数组替换，相当于清空
    Logger::instance()->info("AIClient", "对话历史已清空");
}
```

---

### 第61-64行：setMaxHistoryTokens

```cpp
void AIClient::setMaxHistoryTokens(int tokens)
{
    m_maxHistoryTokens = tokens;  // 直接赋值
}
```

---

### 第66-70行：sendToolResult（默认实现）

```cpp
void AIClient::sendToolResult(const QString &toolCallId, const QString &result)
{
    Q_UNUSED(toolCallId);  // 标记参数为"未使用"，避免编译警告
    Q_UNUSED(result);
}
```

**默认实现是空的**，什么都不做。子类（OpenAICompatibleClient）会覆盖这个方法，真正发送工具结果。

---

### 第72-83行：addMessageToHistory

```cpp
void AIClient::addMessageToHistory(const QString &role, const QString &content)
{
    // 创建一条消息JSON
    QJsonObject msg;
    msg["role"] = role;        // "user" 或 "assistant"
    msg["content"] = content;  // 消息内容
    m_messageHistory.append(msg);  // 加入历史数组

    // 限制历史消息数量，超过50条就删最早的
    while (m_messageHistory.size() > 50) {
        m_messageHistory.removeFirst();
    }
}
```

**作用**：每发一条消息或收到一条回复，都调用这个方法记录下来。

**为什么要限制50条？**
- 历史太长 → 发给AI的请求体太大 → 浪费token、请求慢
- 保留最近50条足够维持上下文

---

## 总结

| 文件 | 作用 |
|------|------|
| AIClient.h | 声明类的结构：纯虚函数（接口）、信号、成员变量 |
| AIClient.cpp | 实现默认方法：构造函数（设置人设）、清空历史、添加消息 |

**核心设计**：
- 4个纯虚函数 = 接口，子类必须实现
- 4个虚函数 = 有默认实现，子类可以覆盖
- 5个信号 = 通知机制，告诉别人"发生了什么"
- protected成员 = 子类可以访问的数据
