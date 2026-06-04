#include "ChatHistory.h"
#include "Logger.h"
#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include <QDateTime>

ChatHistory::ChatHistory(QObject *parent)
    : QObject(parent)
{
    load();
}

QJsonObject ChatHistory::Message::toJson() const
{
    QJsonObject obj;
    obj["role"] = role;
    obj["content"] = content;
    obj["timestamp"] = timestamp;
    return obj;
}

ChatHistory::Message ChatHistory::Message::fromJson(const QJsonObject &obj)
{
    Message msg;
    msg.role = obj["role"].toString();
    msg.content = obj["content"].toString();
    msg.timestamp = obj["timestamp"].toString();
    return msg;
}

void ChatHistory::addMessage(const QString &role, const QString &content)
{
    Message msg;
    msg.role = role;
    msg.content = content;
    msg.timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");

    m_messages.append(msg);

    // 超过最大数量时移除最早的消息（保留system消息）
    while (m_messages.size() > m_maxHistory) {
        m_messages.removeFirst();
    }

    save();
}

QList<ChatHistory::Message> ChatHistory::messages() const
{
    return m_messages;
}

int ChatHistory::count() const
{
    return m_messages.size();
}

void ChatHistory::clear()
{
    m_messages.clear();
    save();
    Logger::instance()->info("ChatHistory", "聊天历史已清空");
}

void ChatHistory::save()
{
    QJsonArray arr;
    for (const auto &msg : m_messages) {
        arr.append(msg.toJson());
    }

    QJsonDocument doc(arr);
    QString path = filePath();
    QDir().mkpath(QFileInfo(path).absolutePath());

    QFile file(path);
    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson());
        file.close();
    } else {
        Logger::instance()->error("ChatHistory", "无法保存聊天历史: " + path);
    }
}

void ChatHistory::load()
{
    QString path = filePath();
    QFile file(path);
    if (!file.exists() || !file.open(QIODevice::ReadOnly)) {
        return;
    }

    QByteArray data = file.readAll();
    file.close();

    QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isArray()) return;

    m_messages.clear();
    QJsonArray arr = doc.array();
    for (const auto &val : arr) {
        if (val.isObject()) {
            m_messages.append(Message::fromJson(val.toObject()));
        }
    }

    Logger::instance()->info("ChatHistory",
        QString("已加载 %1 条聊天记录").arg(m_messages.size()));
}

void ChatHistory::setMaxHistory(int maxCount)
{
    m_maxHistory = maxCount;
}

QJsonArray ChatHistory::buildApiMessages(const QString &systemPrompt) const
{
    QJsonArray arr;

    // 添加系统提示词
    if (!systemPrompt.isEmpty()) {
        QJsonObject sysMsg;
        sysMsg["role"] = "system";
        sysMsg["content"] = systemPrompt;
        arr.append(sysMsg);
    }

    // 添加历史消息
    for (const auto &msg : m_messages) {
        QJsonObject obj;
        obj["role"] = msg.role;
        obj["content"] = msg.content;
        arr.append(obj);
    }

    return arr;
}

QString ChatHistory::filePath() const
{
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
           + "/chat_history.json";
}
