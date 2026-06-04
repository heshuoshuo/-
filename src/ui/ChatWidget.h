#ifndef CHATWIDGET_H
#define CHATWIDGET_H

#include <QWidget>
#include <QScrollArea>
#include <QVBoxLayout>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>

/**
 * @brief 聊天界面组件
 *
 * 实现消息气泡显示、用户输入和自动滚动功能。
 * 支持用户消息、AI回复和系统消息三种类型。
 */
class ChatWidget : public QWidget
{
    Q_OBJECT

public:
    enum class MessageType {
        User,       // 用户消息
        AI,         // AI回复
        System      // 系统消息
    };

    explicit ChatWidget(QWidget *parent = nullptr);

    /// 添加消息
    void addMessage(const QString &text, MessageType type);

    /// 添加系统消息
    void addSystemMessage(const QString &text);

    /// 清空所有消息
    void clearMessages();

    /// 设置输入框启用状态
    void setInputEnabled(bool enabled);

signals:
    /// 用户发送了消息
    void messageSent(const QString &message);

private slots:
    void onSendClicked();
    void onReturnPressed();

private:
    void setupUi();
    void scrollToBottom();
    QWidget* createMessageWidget(const QString &text, MessageType type);
    QString getCurrentTime();

    QScrollArea *m_scrollArea;
    QWidget *m_messagesContainer;
    QVBoxLayout *m_messagesLayout;
    QLineEdit *m_inputField;
    QPushButton *m_sendButton;
};

#endif // CHATWIDGET_H
