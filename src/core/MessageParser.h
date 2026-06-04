#ifndef MESSAGEPARSER_H
#define MESSAGEPARSER_H

#include <QObject>
#include <QString>

/**
 * @brief 用户意图解析器
 *
 * 通过关键词匹配识别用户意图，将消息路由到正确的处理模块。
 * 支持识别：普通聊天、音乐播放、天气查询等意图。
 */
class MessageParser : public QObject
{
    Q_OBJECT

public:
    /// 用户意图枚举
    enum class Intent {
        Chat,           // 普通聊天 -> 发送给AI
        PlayMusic,      // 播放音乐
        SearchMusic,    // 搜索音乐
        StopMusic,      // 停止音乐
        NextTrack,      // 下一曲
        PrevTrack,      // 上一曲
        QueryWeather    // 查询天气
    };
    Q_ENUM(Intent)

    /// 解析结果
    struct Result {
        Intent intent = Intent::Chat;
        QString parameter;  // 提取的参数（歌曲名、城市名等）
    };

    explicit MessageParser(QObject *parent = nullptr);

    /// 解析用户消息，返回意图和参数
    Result parse(const QString &message) const;

    /// 获取意图的中文描述
    static QString intentName(Intent intent);

private:
    /// 检查消息是否包含指定关键词
    bool containsAny(const QString &message, const QStringList &keywords) const;

    /// 从消息中提取参数（关键词后面的内容）
    QString extractParameter(const QString &message, const QStringList &keywords) const;
};

#endif // MESSAGEPARSER_H
