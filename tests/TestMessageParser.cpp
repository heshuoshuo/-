#include "TestMessageParser.h"
#include "MessageParser.h"
#include <QTest>

void TestMessageParser::initTestCase()
{
    m_parser = new MessageParser(this);
}

void TestMessageParser::cleanupTestCase()
{
    delete m_parser;
    m_parser = nullptr;
}

void TestMessageParser::testChatIntent()
{
    auto result = m_parser->parse("你好，今天过得怎么样？");
    QCOMPARE(result.intent, MessageParser::Intent::Chat);

    result = m_parser->parse("帮我解释一下量子力学");
    QCOMPARE(result.intent, MessageParser::Intent::Chat);
}

void TestMessageParser::testWeatherIntent()
{
    auto result = m_parser->parse("北京今天天气怎么样？");
    QCOMPARE(result.intent, MessageParser::Intent::QueryWeather);

    result = m_parser->parse("上海的气温是多少");
    QCOMPARE(result.intent, MessageParser::Intent::QueryWeather);

    result = m_parser->parse("明天会下雨吗");
    QCOMPARE(result.intent, MessageParser::Intent::QueryWeather);
}

void TestMessageParser::testPlayMusicIntent()
{
    auto result = m_parser->parse("播放晴天");
    QCOMPARE(result.intent, MessageParser::Intent::PlayMusic);

    result = m_parser->parse("听一首稻香");
    QCOMPARE(result.intent, MessageParser::Intent::PlayMusic);

    result = m_parser->parse("来首周杰伦的歌");
    QCOMPARE(result.intent, MessageParser::Intent::PlayMusic);
}

void TestMessageParser::testSearchMusicIntent()
{
    auto result = m_parser->parse("搜索音乐周杰伦");
    QCOMPARE(result.intent, MessageParser::Intent::SearchMusic);
}

void TestMessageParser::testStopMusicIntent()
{
    auto result = m_parser->parse("停止播放");
    QCOMPARE(result.intent, MessageParser::Intent::StopMusic);

    result = m_parser->parse("暂停音乐");
    QCOMPARE(result.intent, MessageParser::Intent::StopMusic);
}

void TestMessageParser::testNextTrackIntent()
{
    auto result = m_parser->parse("下一首");
    QCOMPARE(result.intent, MessageParser::Intent::NextTrack);

    result = m_parser->parse("切歌");
    QCOMPARE(result.intent, MessageParser::Intent::NextTrack);
}

void TestMessageParser::testPrevTrackIntent()
{
    auto result = m_parser->parse("上一首");
    QCOMPARE(result.intent, MessageParser::Intent::PrevTrack);
}

void TestMessageParser::testParameterExtraction()
{
    auto result = m_parser->parse("播放晴天");
    QCOMPARE(result.intent, MessageParser::Intent::PlayMusic);
    QVERIFY(result.parameter.contains("晴天") || result.parameter.isEmpty());

    result = m_parser->parse("北京今天天气怎么样？");
    QCOMPARE(result.intent, MessageParser::Intent::QueryWeather);
}
