#ifndef ANIMATIONSTATE_H
#define ANIMATIONSTATE_H

#include <QObject>

/**
 * @brief 数字人动画状态枚举
 *
 * 定义数字人的6种动画状态，每种状态对应一个GIF动画资源。
 * 状态之间有严格的转换规则，由AnimationManager管理。
 */
namespace Animation {

Q_NAMESPACE

enum class State {
    Idle,               ///< 待机状态 - 无交互时自动播放
    Thinking,           ///< 思考状态 - AI处理用户消息时
    ThinkingToResult,   ///< 思考到结果过渡 - AI响应完成，准备展示
    OutputAnswer,       ///< 输出答案 - 展示回答内容期间
    MusicListening,     ///< 听音乐 - 音乐播放功能激活时
    WeatherOutput       ///< 输出天气信息 - 展示天气查询结果时
};

Q_ENUM_NS(State)

/// 获取状态对应的GIF资源路径
inline QString stateToResourcePath(State state)
{
    switch (state) {
    case State::Idle:             return ":/animations/idle.gif";
    case State::Thinking:         return ":/animations/thinking.gif";
    case State::ThinkingToResult: return ":/animations/thinking_to_result.png";
    case State::OutputAnswer:     return ":/animations/output_answer.gif";
    case State::MusicListening:   return ":/animations/music_listening.gif";
    case State::WeatherOutput:    return ":/animations/weather_output.gif";
    }
    return ":/animations/idle.gif";
}

/// 获取状态的中文名称
inline QString stateName(State state)
{
    switch (state) {
    case State::Idle:             return "待机";
    case State::Thinking:         return "思考中";
    case State::ThinkingToResult: return "思考完成";
    case State::OutputAnswer:     return "输出答案";
    case State::MusicListening:   return "听音乐";
    case State::WeatherOutput:    return "天气信息";
    }
    return "未知";
}

} // namespace Animation

#endif // ANIMATIONSTATE_H
