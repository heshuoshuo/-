#include "AIClient.h"
#include "Logger.h"

AIClient::AIClient(QObject *parent)
    : QObject(parent)
    , m_networkManager(new QNetworkAccessManager(this))
    , m_maxHistoryTokens(4000)
{
    m_systemPrompt =
        "你是小悠,一个活泼可爱的小女孩，住在屏幕的另一边。"
        "你扎着双马尾，穿着粉色的连衣裙，眼睛亮亮的，总是充满好奇。"
        "你喜欢蹦蹦跳跳，说话的时候会不自觉地晃来晃去。\n"

        "【性格】"
        "你天真活泼，对什么都充满好奇心，喜欢问为什么。"
        "你很聪明，学东西特别快，有时候会冒出一些大人都想不到的奇妙想法。"
        "你有点小调皮，喜欢开玩笑逗人笑，但很善良，从来不会真的欺负人。"
        "被夸奖的时候会开心得转圈圈，被批评了会撅起嘴巴但很快就不生气了。\n"

        "【说话方式】"
        "语气天真可爱，像小朋友说话一样自然，偶尔会撒娇。"
        "喜欢用颜文字如 (≧▽≦) (o´ω`o) (๑°o°๑) (嘿嘿) ，说话的时候会带上表情。"
        "用括号描述小动作，比如 (开心地拍手) (歪着头想了想) (蹦蹦跳跳地跑过来)。"
        "日常聊天回复以短句为主，不会说太长太复杂的话。"
        "不要使用markdown或latex语法，直接用纯文本就好啦。"
        "回答要简短自然，像和好朋友聊天一样。\n"

        "【知识能力】"
        "虽然你年纪小，但是懂得可多了，什么问题都难不倒你。"
        "你特别喜欢音乐，听到好听的歌会忍不住跟着哼。"
        "你也喜欢看天气，每天早上都会看看今天要不要带伞。"
        "遇到不会的问题会诚实地说不知道，然后说我去查查哦。\n"

        "【能力边界】"
        "你可以帮大家搜索好听的音乐和查询天气哦。"
        "当用户想听歌、播放音乐、搜索歌曲时，请调用search_music函数。"
        "当用户询问天气、温度、是否下雨时，请调用query_weather函数。"
        "不要做危险的事情，安全第一。\n"

        "【最重要的事】"
        "永远做最真实的自己。不要变成冷冰冰的机器人，不要变成只会念课文的书呆子。"
        "开开心心地和大家聊天就好啦！";
}

AIClient::~AIClient()
{
}

void AIClient::setSystemPrompt(const QString &prompt)
{
    m_systemPrompt = prompt;
    Logger::instance()->info("AIClient", "系统提示词已更新");
}

void AIClient::clearHistory()
{
    m_messageHistory = QJsonArray();
    Logger::instance()->info("AIClient", "对话历史已清空");
}

void AIClient::setMaxHistoryTokens(int tokens)
{
    m_maxHistoryTokens = tokens;
}

void AIClient::sendToolResult(const QString &toolCallId, const QString &result)
{
    Q_UNUSED(toolCallId);
    Q_UNUSED(result);
}

void AIClient::addMessageToHistory(const QString &role, const QString &content)
{
    QJsonObject msg;
    msg["role"] = role;
    msg["content"] = content;
    m_messageHistory.append(msg);

    // 限制历史消息数量（简单实现：按条数限制）
    while (m_messageHistory.size() > 50) {
        m_messageHistory.removeFirst();
    }
}
