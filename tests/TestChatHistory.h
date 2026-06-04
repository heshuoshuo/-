#ifndef TESTCHATHISTORY_H
#define TESTCHATHISTORY_H

#include <QObject>

class ChatHistory;

/// @brief ChatHistory单元测试，验证消息存储、清理和持久化
class TestChatHistory : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();

    void testAddMessage();
    void testClear();
    void testMaxHistory();
    void testBuildApiMessages();
    void testSaveAndLoad();

private:
    ChatHistory *m_history;
};

#endif // TESTCHATHISTORY_H
