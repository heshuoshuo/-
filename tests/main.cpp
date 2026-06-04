#include <QTest>
#include <QApplication>
#include "TestMessageParser.h"
#include "TestChatHistory.h"
#include "TestAnimationManager.h"

/**
 * @brief 测试入口
 *
 * 运行所有单元测试。使用QTest框架。
 */
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    int result = 0;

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

    return result;
}
