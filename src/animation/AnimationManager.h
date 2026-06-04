#ifndef ANIMATIONMANAGER_H
#define ANIMATIONMANAGER_H

#include <QObject>
#include <QTimer>
#include <QSet>
#include <QMap>
#include "AnimationState.h"

class GifResourceCache;
class QMovie;

/**
 * @brief 动画状态管理器
 *
 * 管理数字人的动画状态机，控制状态之间的转换。
 * 使用转换表驱动的状态切换，支持200-300ms的交叉淡入淡出过渡。
 *
 * OOP知识点：
 * - 状态模式的应用
 * - 信号槽实现状态通知
 * - 组合关系（包含GifResourceCache）
 */
class AnimationManager : public QObject
{
    Q_OBJECT

public:
    explicit AnimationManager(QObject *parent = nullptr);

    /// 获取当前动画状态
    Animation::State currentState() const;

    /// 切换到新状态
    void switchState(Animation::State newState);

    /// 获取当前状态的QMovie
    QMovie* currentMovie() const;

    /// 获取GIF缓存管理器
    GifResourceCache* gifCache() const;

    /// 检查状态转换是否合法
    bool isValidTransition(Animation::State from, Animation::State to) const;

signals:
    /// 状态发生变化
    void stateChanged(Animation::State newState);

    /// 动画准备好播放（新的QMovie已设置）
    void animationReady(QMovie *movie);

    /// 静态图片准备好显示
    void staticImageReady(const QPixmap &pixmap);

    /// 过渡动画开始
    void transitionStarted();

    /// 过渡动画结束
    void transitionFinished();

    /// 状态消息（用于状态栏显示）
    void statusMessage(const QString &message);

private:
    /// 初始化状态转换表
    void initTransitionTable();

    /// 执行状态切换
    void performTransition(Animation::State newState);

    Animation::State m_currentState;       ///< 当前状态
    GifResourceCache *m_gifCache;          ///< GIF缓存
    QTimer *m_transitionTimer;             ///< 过渡定时器
    Animation::State m_pendingState;       ///< 待切换的状态

    /// 状态转换表：每个状态可以转换到的目标状态集合
    QMap<Animation::State, QSet<Animation::State>> m_transitionTable;
};

#endif // ANIMATIONMANAGER_H
