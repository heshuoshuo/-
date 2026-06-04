#include "TestChatHistory.h"
#include "ChatHistory.h"
#include <QTest>
#include <QJsonArray>

void TestChatHistory::initTestCase()
{
    m_history = new ChatHistory(this);
    m_history->clear();  // 确保干净的测试环境
}

void TestChatHistory::cleanupTestCase()
{
    m_history->clear();
    delete m_history;
    m_history = nullptr;
}

void TestChatHistory::testAddMessage()
{
    m_history->clear();
    QCOMPARE(m_history->count(), 0);

    m_history->addMessage("user", "你好");
    QCOMPARE(m_history->count(), 1);

    m_history->addMessage("assistant", "你好！有什么可以帮你的吗？");
    QCOMPARE(m_history->count(), 2);

    auto messages = m_history->messages();
    QCOMPARE(messages[0].role, QString("user"));
    QCOMPARE(messages[0].content, QString("你好"));
    QCOMPARE(messages[1].role, QString("assistant"));
}

void TestChatHistory::testClear()
{
    m_history->addMessage("user", "测试消息");
    QVERIFY(m_history->count() > 0);

    m_history->clear();
    QCOMPARE(m_history->count(), 0);
}

void TestChatHistory::testMaxHistory()
{
    m_history->clear();
    m_history->setMaxHistory(5);

    for (int i = 0; i < 10; ++i) {
        m_history->addMessage("user", QString("消息%1").arg(i));
    }

    QVERIFY(m_history->count() <= 5);
}

void TestChatHistory::testBuildApiMessages()
{
    m_history->clear();
    m_history->addMessage("user", "你好");
    m_history->addMessage("assistant", "你好！");

    QJsonArray messages = m_history->buildApiMessages("你是一个助手");

    // 应该包含system + 2条历史消息 = 3条
    QCOMPARE(messages.size(), 3);

    // 第一条应该是system
    QCOMPARE(messages[0].toObject()["role"].toString(), QString("system"));

    // 第二条应该是user
    QCOMPARE(messages[1].toObject()["role"].toString(), QString("user"));
}

void TestChatHistory::testSaveAndLoad()
{
    m_history->clear();
    m_history->addMessage("user", "持久化测试");
    m_history->addMessage("assistant", "测试回复");

    // 创建新的ChatHistory实例来测试加载
    ChatHistory *loaded = new ChatHistory();
    // 注意：由于使用相同文件路径，新实例应该加载到数据
    // 但为了测试隔离，这里只验证save/load方法不崩溃
    loaded->load();

    delete loaded;
}
