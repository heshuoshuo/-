# AI模块逐行讲解 — DeepSeekClient + AIClientFactory

---

## 文件5：`src/ai/DeepSeekClient.h`（头文件）

---

### 第4行：引入父类

```cpp
#include "OpenAICompatibleClient.h"
```

因为要继承 OpenAICompatibleClient。

---

### 第12行：类声明

```cpp
class DeepSeekClient : public OpenAICompatibleClient
```

**继承 OpenAICompatibleClient**，不是直接继承 AIClient。

继承链：`QObject → AIClient → OpenAICompatibleClient → DeepSeekClient`

---

### 第17-18行：构造和析构

```cpp
explicit DeepSeekClient(QObject *parent = nullptr);
~DeepSeekClient() override;
```

---

### 第20行：覆盖 providerName

```cpp
QString providerName() const override;
```

只覆盖了这一个方法。其他方法（sendMessage、setApiKey 等）全部从父类继承，不需要重新写。

---

## 文件6：`src/ai/DeepSeekClient.cpp`（实现文件）

**整个文件只有19行，是最简单的文件。**

---

### 第3-9行：构造函数

```cpp
DeepSeekClient::DeepSeekClient(QObject *parent)
    : OpenAICompatibleClient(parent)  // 调用父类构造函数
{
    setBaseUrl("https://api.deepseek.com/v1");  // DeepSeek的API地址
    setModel("deepseek-chat");                   // DeepSeek的模型名
}
```

**只做了两件事**：设置API地址和模型名。

其他所有功能（发HTTP请求、解析JSON、处理Function Calling）全部从 OpenAICompatibleClient 继承。

---

### 第11-13行：析构函数

```cpp
DeepSeekClient::~DeepSeekClient()
{
}
```

空的，不需要额外清理。

---

### 第15-18行：providerName

```cpp
QString DeepSeekClient::providerName() const
{
    return "DeepSeek";  // 返回服务商名称
}
```

---

### 总结：DeepSeekClient 只有3行有效代码

```cpp
setBaseUrl("https://api.deepseek.com/v1");
setModel("deepseek-chat");
return "DeepSeek";
```

**这就是多态和继承的威力**：几百行的通信逻辑在父类里写好了，子类只需要配置3行。

---

## 文件7：`src/ai/AIClientFactory.h`（头文件）

---

### 第7行：前向声明

```cpp
class AIClient;
```

**前向声明**：告诉编译器"有一个叫 AIClient 的类"，但不 `#include "AIClient.h"`。

好处：减少头文件依赖，加快编译速度。因为这里只需要 AIClient 的指针，不需要知道它的完整定义。

---

### 第17行：类声明

```cpp
class AIClientFactory : public QObject
```

继承 QObject（为了用 Q_OBJECT 宏，虽然这个类其实不太需要信号槽）。

---

### 第25行：createClient（核心方法）

```cpp
static AIClient* createClient(const QString &provider, QObject *parent = nullptr);
```

- `static` — 静态方法，不需要创建对象就能调用：`AIClientFactory::createClient("DeepSeek")`
- 返回 `AIClient*` — 返回父类指针，实际指向子类对象（多态）

---

### 第28行：supportedProviders

```cpp
static QStringList supportedProviders();
```

返回支持的服务商列表，用于设置界面的下拉框。

---

## 文件8：`src/ai/AIClientFactory.cpp`（实现文件）

---

### 第1-6行：引入依赖

```cpp
#include "AIClientFactory.h"
#include "AIClient.h"
#include "DeepSeekClient.h"           // 要创建DeepSeekClient，必须include
#include "OpenAICompatibleClient.h"   // 要创建OpenAICompatibleClient，必须include
#include "AppConfig.h"
#include "Logger.h"
```

工厂需要知道所有具体的子类，所以要 include 所有子类的头文件。

---

### 第13-38行：createClient（工厂核心逻辑）

```cpp
AIClient* AIClientFactory::createClient(const QString &provider, QObject *parent)
{
    AIClient *client = nullptr;  // 父类指针

    // 根据provider字符串创建不同的子类
    if (provider == "DeepSeek") {
        client = new DeepSeekClient(parent);     // 创建DeepSeek客户端
    } else {
        client = new OpenAICompatibleClient(parent);  // 默认创建通用客户端
    }

    // 从配置文件加载设置
    AppConfig *config = AppConfig::instance();
    client->setApiKey(config->aiApiKey());  // 设置API密钥

    // 如果是OpenAI兼容客户端，还设置baseUrl和model
    OpenAICompatibleClient *oaClient = qobject_cast<OpenAICompatibleClient*>(client);
    if (oaClient) {
        oaClient->setBaseUrl(config->aiBaseUrl());
        oaClient->setModel(config->aiModelName());
    }

    Logger::instance()->info("AIClientFactory",
        QString("已创建 %1 客户端, 模型: %2").arg(provider, client->modelName()));

    return client;  // 返回父类指针（多态）
}
```

**关键点**：

1. **返回类型是 `AIClient*`**（父类指针），但实际创建的是 `DeepSeekClient`（子类对象）
2. **`qobject_cast`** — Qt的类型转换，类似 `dynamic_cast`。检查 client 是否是 OpenAICompatibleClient 类型，如果是就设置 baseUrl 和 model
3. **从 AppConfig 读配置** — 不是写死的，用户可以在设置界面修改

---

### 第40-43行：supportedProviders

```cpp
QStringList AIClientFactory::supportedProviders()
{
    return {"DeepSeek", "Custom OpenAI-Compatible"};
}
```

返回支持的服务商名称列表。

---

## 工厂模式的完整流程

```
DigitalHuman::initModules()
    ↓
m_aiClient = AIClientFactory::createClient("DeepSeek", this);
    ↓
AIClientFactory::createClient() 内部：
    1. provider == "DeepSeek" → new DeepSeekClient(parent)
    2. 从配置读取 apiKey、baseUrl、model
    3. 返回 AIClient* 指针
    ↓
m_aiClient 实际指向 DeepSeekClient 对象
    ↓
后续调用 m_aiClient->sendMessage() 时：
    实际执行的是 OpenAICompatibleClient::sendMessage()
    （因为 DeepSeekClient 没有覆盖 sendMessage，用父类的）
```

---

## 继承链总结

```
QObject（Qt基类）
  └── AIClient（抽象基类，定义接口）
        └── OpenAICompatibleClient（实现OpenAI协议）
              └── DeepSeekClient（只配置地址和模型名）

每层做什么：
  QObject → 提供信号槽
  AIClient → 定义 sendMessage/setApiKey 等接口
  OpenAICompatibleClient → 实现HTTP请求、JSON解析、Function Calling
  DeepSeekClient → 填3行配置（地址、模型、服务商名）
```
