#ifndef CHATHISTORY_H
#define CHATHISTORY_H

#include <QObject>
#include <QString>
#include <QList>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>

/**
 * @brief 聊天历史管理类
 *
 * 使用JSON文件实现聊天记录的本地持久化存储。
 * 支持消息的添加、查询、删除和清空操作。
 */
class ChatHistory : public QObject
{
    Q_OBJECT

public:
    /// 单条消息结构
    struct Message {
        QString role;       // "user", "assistant", "system"
        QString content;    // 消息内容
        QString timestamp;  // 时间戳

        QJsonObject toJson() const;
        static Message fromJson(const QJsonObject &obj);
    };

    explicit ChatHistory(QObject *parent = nullptr);

    /// 添加一条消息
    void addMessage(const QString &role, const QString &content);

    /// 获取所有消息
    QList<Message> messages() const;

    /// 获取消息数量
    int count() const;

    /// 清空所有消息
    void clear();

    /// 保存到文件
    void save();

    /// 从文件加载
    void load();

    /// 设置最大历史消息数
    void setMaxHistory(int maxCount);

    /// 构建发送给API的消息数组（含系统提示词）
    QJsonArray buildApiMessages(const QString &systemPrompt) const;

private:
    QString filePath() const;

    QList<Message> m_messages;
    int m_maxHistory = 100;
};

#endif // CHATHISTORY_H
