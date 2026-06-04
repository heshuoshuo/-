#include "MessageParser.h"
#include <QRegularExpression>

MessageParser::MessageParser(QObject *parent)
    : QObject(parent)
{
}

MessageParser::Result MessageParser::parse(const QString &message) const
{
    Result result;
    QString msg = message.trimmed().toLower();

    // 天气查询关键词
    QStringList weatherKeywords = {"天气", "气温", "温度", "下雨", "下雪", "晴天", "阴天"};
    if (containsAny(msg, weatherKeywords)) {
        result.intent = Intent::QueryWeather;
        result.parameter = extractParameter(message, {"天气", "气温"});
        return result;
    }

    // 停止音乐
    QStringList stopKeywords = {"停止播放", "停止音乐", "暂停播放", "暂停音乐", "不要放了", "别放了"};
    if (containsAny(msg, stopKeywords)) {
        result.intent = Intent::StopMusic;
        return result;
    }

    // 下一曲
    QStringList nextKeywords = {"下一首", "下一曲", "切歌", "换一首"};
    if (containsAny(msg, nextKeywords)) {
        result.intent = Intent::NextTrack;
        return result;
    }

    // 上一曲
    QStringList prevKeywords = {"上一首", "上一曲"};
    if (containsAny(msg, prevKeywords)) {
        result.intent = Intent::PrevTrack;
        return result;
    }

    // 搜索音乐
    QStringList searchKeywords = {"搜索音乐", "搜索歌曲", "找歌", "搜歌"};
    if (containsAny(msg, searchKeywords)) {
        result.intent = Intent::SearchMusic;
        result.parameter = extractParameter(message, searchKeywords);
        return result;
    }

    // 播放音乐
    QStringList playKeywords = {"播放", "放一首", "听歌", "听音乐", "来一首", "来首"};
    if (containsAny(msg, playKeywords)) {
        result.intent = Intent::PlayMusic;
        result.parameter = extractParameter(message, playKeywords);
        return result;
    }

    // 默认为普通聊天
    result.intent = Intent::Chat;
    return result;
}

QString MessageParser::intentName(Intent intent)
{
    switch (intent) {
    case Intent::Chat:          return "普通聊天";
    case Intent::PlayMusic:     return "播放音乐";
    case Intent::SearchMusic:   return "搜索音乐";
    case Intent::StopMusic:     return "停止音乐";
    case Intent::NextTrack:     return "下一曲";
    case Intent::PrevTrack:     return "上一曲";
    case Intent::QueryWeather:  return "查询天气";
    }
    return "未知";
}

bool MessageParser::containsAny(const QString &message, const QStringList &keywords) const
{
    for (const QString &keyword : keywords) {
        if (message.contains(keyword)) {
            return true;
        }
    }
    return false;
}

QString MessageParser::extractParameter(const QString &message, const QStringList &keywords) const
{
    for (const QString &keyword : keywords) {
        int idx = message.indexOf(keyword);
        if (idx >= 0) {
            // 提取关键词后面的内容作为参数
            QString param = message.mid(idx + keyword.length()).trimmed();
            // 去掉常见的连接词
            static QRegularExpression regEx("^(的|了|吧|吗|呢|啊|嘛|呀)\\s*");
            param.remove(regEx);
            return param.trimmed();
        }
    }
    return QString();
}
