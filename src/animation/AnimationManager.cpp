#include "AnimationManager.h"
#include "GifResourceCache.h"
#include "Logger.h"
#include <QMovie>

AnimationManager::AnimationManager(QObject *parent)
    : QObject(parent)
    , m_currentState(Animation::State::Idle)
    , m_gifCache(new GifResourceCache(this))
    , m_transitionTimer(new QTimer(this))
{
    initTransitionTable();

    // 过渡定时器设置（1500ms过渡时间，让ThinkingToResult动画有足够时间播放）
    m_transitionTimer->setSingleShot(true);
    connect(m_transitionTimer, &QTimer::timeout, this, [this]() {
        m_currentState = m_pendingState;
        QMovie *movie = m_gifCache->getMovie(m_currentState);
        emit animationReady(movie);
        emit transitionFinished();
        emit stateChanged(m_currentState);
        emit statusMessage(Animation::stateName(m_currentState));

        Logger::instance()->info("AnimationManager",
            QString("过渡完成，当前状态: %1").arg(Animation::stateName(m_currentState)));
    });

    // 预加载所有GIF资源
    m_gifCache->preloadAll();

    Logger::instance()->info("AnimationManager", "动画管理器初始化完成");
}

Animation::State AnimationManager::currentState() const
{
    return m_currentState;
}

void AnimationManager::switchState(Animation::State newState)
{
    if (newState == m_currentState) {
        return;  // 相同状态无需切换
    }

    if (!isValidTransition(m_currentState, newState)) {
        Logger::instance()->warning("AnimationManager",
            QString("非法状态转换: %1 -> %2")
                .arg(Animation::stateName(m_currentState))
                .arg(Animation::stateName(newState)));
        return;
    }

    performTransition(newState);
}

QMovie* AnimationManager::currentMovie() const
{
    return m_gifCache->getMovie(m_currentState);
}

GifResourceCache* AnimationManager::gifCache() const
{
    return m_gifCache;
}

bool AnimationManager::isValidTransition(Animation::State from, Animation::State to) const
{
    if (m_transitionTable.contains(from)) {
        return m_transitionTable[from].contains(to);
    }
    return false;
}

void AnimationManager::initTransitionTable()
{
    // 定义所有合法的状态转换
    // 待机 -> 思考（AI请求开始）
    m_transitionTable[Animation::State::Idle]
        << Animation::State::Thinking
        << Animation::State::MusicListening
        << Animation::State::WeatherOutput;

    // 思考 -> 思考到结果过渡（AI响应完成）
    m_transitionTable[Animation::State::Thinking]
        << Animation::State::ThinkingToResult
        << Animation::State::Idle;  // 错误时可回到待机

    // 思考到结果过渡 -> 输出答案（或直接到听音乐）
    m_transitionTable[Animation::State::ThinkingToResult]
        << Animation::State::OutputAnswer
        << Animation::State::MusicListening;

    // 输出答案 -> 待机 或 听音乐（TTS念完后）
    m_transitionTable[Animation::State::OutputAnswer]
        << Animation::State::Idle
        << Animation::State::MusicListening;

    // 听音乐 -> 待机（音乐停止）或 思考（用户发消息）
    m_transitionTable[Animation::State::MusicListening]
        << Animation::State::Idle
        << Animation::State::Thinking;

    // 天气信息 -> 输出答案 -> 待机
    m_transitionTable[Animation::State::WeatherOutput]
        << Animation::State::OutputAnswer
        << Animation::State::Idle;

    Logger::instance()->info("AnimationManager", "状态转换表初始化完成");
}

void AnimationManager::performTransition(Animation::State newState)
{
    Logger::instance()->info("AnimationManager",
        QString("状态转换: %1 -> %2")
            .arg(Animation::stateName(m_currentState))
            .arg(Animation::stateName(newState)));

    emit transitionStarted();

    // 检查是否为静态图片
    if (m_gifCache->isStaticImage(newState)) {
        QPixmap pixmap = m_gifCache->getPixmap(newState);
        m_currentState = newState;
        emit staticImageReady(pixmap);
        emit stateChanged(newState);
        emit statusMessage(Animation::stateName(newState));
    } else {
        // 获取新状态的QMovie并切换
        QMovie *newMovie = m_gifCache->getMovie(newState);
        m_currentState = newState;
        emit animationReady(newMovie);
        emit stateChanged(newState);
        emit statusMessage(Animation::stateName(newState));
    }

    // ThinkingToResult：1500ms后自动切换到OutputAnswer
    if (newState == Animation::State::ThinkingToResult) {
        m_pendingState = Animation::State::OutputAnswer;
        m_transitionTimer->start(1500);
    } else {
        emit transitionFinished();
    }
}
