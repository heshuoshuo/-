#ifndef TESTMESSAGEPARSER_H
#define TESTMESSAGEPARSER_H

#include <QObject>

class MessageParser;

/// @brief MessageParser单元测试，验证意图识别和参数提取
class TestMessageParser : public QObject
{
    Q_OBJECT

private slots:
    void initTestCase();
    void cleanupTestCase();

    void testChatIntent();
    void testWeatherIntent();
    void testPlayMusicIntent();
    void testSearchMusicIntent();
    void testStopMusicIntent();
    void testNextTrackIntent();
    void testPrevTrackIntent();
    void testParameterExtraction();

private:
    MessageParser *m_parser;
};

#endif // TESTMESSAGEPARSER_H
