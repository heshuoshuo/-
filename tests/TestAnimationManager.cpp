#include "TestAnimationManager.h"
#include "AnimationManager.h"
#include <QTest>

void TestAnimationManager::initTestCase()
{
    m_manager = new AnimationManager(this);
}

void TestAnimationManager::cleanupTestCase()
{
    delete m_manager;
    m_manager = nullptr;
}

void TestAnimationManager::testInitialState()
{
    QCOMPARE(m_manager->currentState(), Animation::State::Idle);
}

void TestAnimationManager::testValidTransitions()
{
    // Idle -> Thinking
    m_manager->switchState(Animation::State::Thinking);
    QCOMPARE(m_manager->currentState(), Animation::State::Thinking);

    // Thinking -> ThinkingToResult
    m_manager->switchState(Animation::State::ThinkingToResult);
    // 注意：ThinkingToResult会通过定时器自动转到OutputAnswer
    // 这里测试转换是否被接受

    // 重置到Idle
    m_manager->switchState(Animation::State::Idle);
    QCOMPARE(m_manager->currentState(), Animation::State::Idle);

    // Idle -> MusicListening
    m_manager->switchState(Animation::State::MusicListening);
    QCOMPARE(m_manager->currentState(), Animation::State::MusicListening);

    // MusicListening -> Idle
    m_manager->switchState(Animation::State::Idle);
    QCOMPARE(m_manager->currentState(), Animation::State::Idle);

    // Idle -> WeatherOutput
    m_manager->switchState(Animation::State::WeatherOutput);
    QCOMPARE(m_manager->currentState(), Animation::State::WeatherOutput);
}

void TestAnimationManager::testInvalidTransitions()
{
    // 重置到Idle
    m_manager->switchState(Animation::State::Idle);

    // Idle -> OutputAnswer 是非法转换
    Animation::State before = m_manager->currentState();
    m_manager->switchState(Animation::State::OutputAnswer);
    // 状态不应该改变
    QCOMPARE(m_manager->currentState(), before);
}

void TestAnimationManager::testStateNames()
{
    QCOMPARE(Animation::stateName(Animation::State::Idle), QString("待机"));
    QCOMPARE(Animation::stateName(Animation::State::Thinking), QString("思考中"));
    QCOMPARE(Animation::stateName(Animation::State::MusicListening), QString("听音乐"));
    QCOMPARE(Animation::stateName(Animation::State::WeatherOutput), QString("天气信息"));
}
