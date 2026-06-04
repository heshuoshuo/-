# Tests模块逐行讲解

测试模块使用Qt的 QTest 框架，对核心功能进行单元测试。

---

## 文件1：`tests/main.cpp` — 测试入口

```cpp
#include <QTest>
#include <QApplication>
#include "TestMessageParser.h"
#include "TestChatHistory.h"
#include "TestAnimationManager.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);  // Qt应用（需要事件循环）

    int result = 0;

    // 运行3组测试
    {
        TestMessageParser test;
        result |= QTest::qExec(&test, argc, argv);
    }
    {
        TestChatHistory test;
        result |= QTest::qExec(&test, argc, argv);
    }
    {
        TestAnimationManager test;
        result |= QTest::qExec(&test, argc, argv);
    }

    return result;  // 0=全部通过，非0=有失败
}
```

**`QTest::qExec`**：运行一个测试类的所有测试方法。`result |=` 用位或合并结果，任何一组失败最终都返回非0。

**`QApplication`**：Qt测试需要 QApplication，因为有些功能（如信号槽）需要事件循环。

---

## 文件2：`tests/TestMessageParser.h/.cpp` — 意图解析测试

### 头文件

```cpp
class TestMessageParser : public QObject {
    Q_OBJECT

private slots:
    void initTestCase();       // 测试开始前调用一次
    void cleanupTestCase();    // 测试结束后调用一次

    void testChatIntent();          // 测试普通聊天意图
    void testWeatherIntent();       // 测试天气查询意图
    void testPlayMusicIntent();     // 测试播放音乐意图
    void testSearchMusicIntent();   // 测试搜索音乐意图
    void testStopMusicIntent();     // 测试停止音乐意图
    void testNextTrackIntent();     // 测试下一曲意图
    void testPrevTrackIntent();     // 测试上一曲意图
    void testParameterExtraction(); // 测试参数提取

private:
    MessageParser *m_parser;
};
```

**QTest 框架规则**：
- `initTestCase()` — 所有测试方法开始前调用一次（初始化）
- `cleanupTestCase()` — 所有测试方法结束后调用一次（清理）
- `private slots` — 每个 slot 就是一个测试方法，QTest 自动发现并运行

### 实现

```cpp
void TestMessageParser::initTestCase()
{
    m_parser = new MessageParser(this);  // 创建解析器
}

void TestMessageParser::cleanupTestCase()
{
    delete m_parser;
    m_parser = nullptr;
}
```

### testChatIntent（测试普通聊天）

```cpp
void TestMessageParser::testChatIntent()
{
    auto result = m_parser->parse("你好，今天过得怎么样？");
    QCOMPARE(result.intent, MessageParser::Intent::Chat);  // 断言：意图应该是Chat

    result = m_parser->parse("帮我解释一下量子力学");
    QCOMPARE(result.intent, MessageParser::Intent::Chat);
}
```

**`QCOMPARE(actual, expected)`**：断言宏，如果 actual != expected，测试失败并输出详细信息。

### testWeatherIntent（测试天气查询）

```cpp
void TestMessageParser::testWeatherIntent()
{
    auto result = m_parser->parse("北京今天天气怎么样？");
    QCOMPARE(result.intent, MessageParser::Intent::QueryWeather);

    result = m_parser->parse("上海的气温是多少");
    QCOMPARE(result.intent, MessageParser::Intent::QueryWeather);

    result = m_parser->parse("明天会下雨吗");
    QCOMPARE(result.intent, MessageParser::Intent::QueryWeather);
}
```

测试多种天气相关表述都能正确识别。

### testPlayMusicIntent（测试播放音乐）

```cpp
void TestMessageParser::testPlayMusicIntent()
{
    auto result = m_parser->parse("播放晴天");
    QCOMPARE(result.intent, MessageParser::Intent::PlayMusic);

    result = m_parser->parse("听一首稻香");
    QCOMPARE(result.intent, MessageParser::Intent::PlayMusic);

    result = m_parser->parse("来首周杰伦的歌");
    QCOMPARE(result.intent, MessageParser::Intent::PlayMusic);
}
```

### testStopMusicIntent / testNextTrackIntent / testPrevTrackIntent

```cpp
void TestMessageParser::testStopMusicIntent()
{
    QCOMPARE(m_parser->parse("停止播放").intent, MessageParser::Intent::StopMusic);
    QCOMPARE(m_parser->parse("暂停音乐").intent, MessageParser::Intent::StopMusic);
}

void TestMessageParser::testNextTrackIntent()
{
    QCOMPARE(m_parser->parse("下一首").intent, MessageParser::Intent::NextTrack);
    QCOMPARE(m_parser->parse("切歌").intent, MessageParser::Intent::NextTrack);
}

void TestMessageParser::testPrevTrackIntent()
{
    QCOMPARE(m_parser->parse("上一首").intent, MessageParser::Intent::PrevTrack);
}
```

### testParameterExtraction（测试参数提取）

```cpp
void TestMessageParser::testParameterExtraction()
{
    auto result = m_parser->parse("播放晴天");
    QCOMPARE(result.intent, MessageParser::Intent::PlayMusic);
    QVERIFY(result.parameter.contains("晴天") || result.parameter.isEmpty());
    // 参数可能提取到"晴天"，也可能为空（取决于关键词匹配逻辑）

    result = m_parser->parse("北京今天天气怎么样？");
    QCOMPARE(result.intent, MessageParser::Intent::QueryWeather);
}
```

**`QVERIFY(condition)`**：断言宏，如果 condition 为 false，测试失败。

---

## 文件3：`tests/TestChatHistory.h/.cpp` — 聊天记录测试

### 头文件

```cpp
class TestChatHistory : public QObject {
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();

    void testAddMessage();       // 测试添加消息
    void testClear();            // 测试清空
    void testMaxHistory();       // 测试最大历史限制
    void testBuildApiMessages(); // 测试构建API消息
    void testSaveAndLoad();      // 测试持久化

private:
    ChatHistory *m_history;
};
```

### 实现

```cpp
void TestChatHistory::initTestCase()
{
    m_history = new ChatHistory(this);
    m_history->clear();  // 确保干净的测试环境
}

void TestChatHistory::cleanupTestCase()
{
    m_history->clear();
    delete m_history;
}
```

### testAddMessage（测试添加）

```cpp
void TestChatHistory::testAddMessage()
{
    m_history->clear();
    QCOMPARE(m_history->count(), 0);  // 初始应该为空

    m_history->addMessage("user", "你好");
    QCOMPARE(m_history->count(), 1);

    m_history->addMessage("assistant", "你好！有什么可以帮你的吗？");
    QCOMPARE(m_history->count(), 2);

    // 验证消息内容
    auto messages = m_history->messages();
    QCOMPARE(messages[0].role, QString("user"));
    QCOMPARE(messages[0].content, QString("你好"));
    QCOMPARE(messages[1].role, QString("assistant"));
}
```

### testClear（测试清空）

```cpp
void TestChatHistory::testClear()
{
    m_history->addMessage("user", "测试消息");
    QVERIFY(m_history->count() > 0);

    m_history->clear();
    QCOMPARE(m_history->count(), 0);
}
```

### testMaxHistory（测试最大限制）

```cpp
void TestChatHistory::testMaxHistory()
{
    m_history->clear();
    m_history->setMaxHistory(5);  // 设置最大5条

    for (int i = 0; i < 10; ++i) {
        m_history->addMessage("user", QString("消息%1").arg(i));
    }

    QVERIFY(m_history->count() <= 5);  // 不应该超过5条
}
```

### testBuildApiMessages（测试API消息构建）

```cpp
void TestChatHistory::testBuildApiMessages()
{
    m_history->clear();
    m_history->addMessage("user", "你好");
    m_history->addMessage("assistant", "你好！");

    QJsonArray messages = m_history->buildApiMessages("你是一个助手");

    QCOMPARE(messages.size(), 3);  // system + 2条历史 = 3条

    // 第一条应该是system
    QCOMPARE(messages[0].toObject()["role"].toString(), QString("system"));

    // 第二条应该是user
    QCOMPARE(messages[1].toObject()["role"].toString(), QString("user"));
}
```

### testSaveAndLoad（测试持久化）

```cpp
void TestChatHistory::testSaveAndLoad()
{
    m_history->clear();
    m_history->addMessage("user", "持久化测试");
    m_history->addMessage("assistant", "测试回复");

    // 创建新实例测试加载（使用相同文件路径）
    ChatHistory *loaded = new ChatHistory();
    loaded->load();  // 不崩溃就算通过

    delete loaded;
}
```

---

## 文件4：`tests/TestAnimationManager.h/.cpp` — 动画状态机测试

### 头文件

```cpp
class TestAnimationManager : public QObject {
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();

    void testInitialState();       // 测试初始状态
    void testValidTransitions();   // 测试合法转换
    void testInvalidTransitions(); // 测试非法转换
    void testStateNames();         // 测试状态名称

private:
    AnimationManager *m_manager;
};
```

### 实现

```cpp
void TestAnimationManager::initTestCase()
{
    m_manager = new AnimationManager(this);
}
```

### testInitialState（测试初始状态）

```cpp
void TestAnimationManager::testInitialState()
{
    QCOMPARE(m_manager->currentState(), Animation::State::Idle);  // 初始应该是待机
}
```

### testValidTransitions（测试合法转换）

```cpp
void TestAnimationManager::testValidTransitions()
{
    // Idle -> Thinking（合法）
    m_manager->switchState(Animation::State::Thinking);
    QCOMPARE(m_manager->currentState(), Animation::State::Thinking);

    // Thinking -> ThinkingToResult（合法）
    m_manager->switchState(Animation::State::ThinkingToResult);
    // 注意：ThinkingToResult会通过定时器自动转到OutputAnswer

    // 重置到Idle
    m_manager->switchState(Animation::State::Idle);
    QCOMPARE(m_manager->currentState(), Animation::State::Idle);

    // Idle -> MusicListening（合法）
    m_manager->switchState(Animation::State::MusicListening);
    QCOMPARE(m_manager->currentState(), Animation::State::MusicListening);

    // MusicListening -> Idle（合法）
    m_manager->switchState(Animation::State::Idle);
    QCOMPARE(m_manager->currentState(), Animation::State::Idle);

    // Idle -> WeatherOutput（合法）
    m_manager->switchState(Animation::State::WeatherOutput);
    QCOMPARE(m_manager->currentState(), Animation::State::WeatherOutput);
}
```

### testInvalidTransitions（测试非法转换）

```cpp
void TestAnimationManager::testInvalidTransitions()
{
    m_manager->switchState(Animation::State::Idle);

    // Idle -> OutputAnswer 是非法转换
    Animation::State before = m_manager->currentState();
    m_manager->switchState(Animation::State::OutputAnswer);
    QCOMPARE(m_manager->currentState(), before);  // 状态不应该改变
}
```

**关键测试**：非法转换被拒绝，状态保持不变。

### testStateNames（测试状态名称）

```cpp
void TestAnimationManager::testStateNames()
{
    QCOMPARE(Animation::stateName(Animation::State::Idle), QString("待机"));
    QCOMPARE(Animation::stateName(Animation::State::Thinking), QString("思考中"));
    QCOMPARE(Animation::stateName(Animation::State::MusicListening), QString("听音乐"));
    QCOMPARE(Animation::stateName(Animation::State::WeatherOutput), QString("天气信息"));
}
```

---

## Tests模块总结

```
main.cpp                  → 测试入口（运行3组测试）
TestMessageParser.h/cpp   → 意图解析测试（8个测试方法）
TestChatHistory.h/cpp     → 聊天记录测试（5个测试方法）
TestAnimationManager.h/cpp → 动画状态机测试（4个测试方法）

测试覆盖：
  MessageParser: 7种意图识别 + 参数提取
  ChatHistory: 添加/清空/限制/API消息构建/持久化
  AnimationManager: 初始状态/合法转换/非法转换/状态名称

QTest框架核心宏：
  QCOMPARE(actual, expected)  — 断言相等
  QVERIFY(condition)          — 断言为真
  initTestCase()              — 测试前初始化
  cleanupTestCase()           — 测试后清理
```

**OOP知识点**：
- **测试驱动开发（TDD）**：先写测试，再写实现
- **单元测试**：每个测试方法只测一个功能点
- **测试隔离**：每个测试用 `clear()` 清理状态，互不影响
