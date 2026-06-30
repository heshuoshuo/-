#include "ChatWidget.h"
#include <QHBoxLayout>
#include <QDateTime>
#include <QScrollBar>
#include <QKeyEvent>

ChatWidget::ChatWidget(QWidget *parent)
    : QWidget(parent)
    , m_isListening(false)
{
    setupUi();
}

void ChatWidget::addMessage(const QString &text, MessageType type)
{
    QWidget *msgWidget = createMessageWidget(text, type);
    m_messagesLayout->addWidget(msgWidget);
    scrollToBottom();
}

void ChatWidget::addSystemMessage(const QString &text)
{
    addMessage(text, MessageType::System);
}

void ChatWidget::clearMessages()
{
    // 移除所有消息组件
    QLayoutItem *item;
    while ((item = m_messagesLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }
}

void ChatWidget::setInputEnabled(bool enabled)
{
    m_inputField->setEnabled(enabled);
    m_sendButton->setEnabled(enabled);
}

void ChatWidget::onSendClicked()
{
    QString text = m_inputField->text().trimmed();
    if (text.isEmpty()) return;

    addMessage(text, MessageType::User);
    m_inputField->clear();
    emit messageSent(text);
}

void ChatWidget::onReturnPressed()
{
    onSendClicked();
}

void ChatWidget::onMicClicked()
{
    if (m_isListening) {
        emit stopListeningRequested();
    } else {
        emit startListeningRequested();
    }
}

void ChatWidget::onSpeechRecognized(const QString &text)
{
    if (text.isEmpty()) return;

    addMessage(text, MessageType::User);
    m_inputField->clear();
}

void ChatWidget::onListeningStateChanged(bool listening)
{
    m_isListening = listening;
    if (listening) {
        m_micButton->setStyleSheet(
            "QPushButton {"
            "  background-color: #e53935;"
            "  color: white;"
            "  border: none;"
            "  border-radius: 18px;"
            "  font-size: 16px;"
            "}"
            "QPushButton:hover {"
            "  background-color: #c62828;"
            "}"
        );
        m_micButton->setText("⏹");
        m_micButton->setToolTip("停止语音输入");
        m_inputField->setPlaceholderText("正在聆听...");
    } else {
        m_micButton->setStyleSheet(
            "QPushButton {"
            "  background-color: #43a047;"
            "  color: white;"
            "  border: none;"
            "  border-radius: 18px;"
            "  font-size: 16px;"
            "}"
            "QPushButton:hover {"
            "  background-color: #2e7d32;"
            "}"
        );
        m_micButton->setText("🎤");
        m_micButton->setToolTip("语音输入");
        m_inputField->setPlaceholderText("输入消息...");
    }
}

void ChatWidget::setupUi()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // 消息显示区域
    m_scrollArea = new QScrollArea(this);
    m_scrollArea->setWidgetResizable(true);
    m_scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_scrollArea->setStyleSheet("QScrollArea { border: none; background-color: #fafafa; }");

    m_messagesContainer = new QWidget();
    m_messagesLayout = new QVBoxLayout(m_messagesContainer);
    m_messagesLayout->setContentsMargins(15, 15, 15, 15);
    m_messagesLayout->setSpacing(10);
    m_messagesLayout->addStretch();

    m_scrollArea->setWidget(m_messagesContainer);
    mainLayout->addWidget(m_scrollArea);

    // 输入区域
    QWidget *inputArea = new QWidget(this);
    inputArea->setFixedHeight(50);
    inputArea->setStyleSheet("background-color: white; border-top: 1px solid #e0e0e0;");

    QHBoxLayout *inputLayout = new QHBoxLayout(inputArea);
    inputLayout->setContentsMargins(10, 5, 10, 5);

    m_inputField = new QLineEdit(inputArea);
    m_inputField->setPlaceholderText("输入消息...");
    m_inputField->setStyleSheet(
        "QLineEdit {"
        "  border: 1px solid #ddd;"
        "  border-radius: 18px;"
        "  padding: 8px 15px;"
        "  font-size: 14px;"
        "  color: #333;"
        "  background-color: #fff;"
        "}"
        "QLineEdit:focus {"
        "  border-color: #1976d2;"
        "}"
    );
    connect(m_inputField, &QLineEdit::returnPressed, this, &ChatWidget::onReturnPressed);

    m_sendButton = new QPushButton("发送", inputArea);
    m_sendButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #1976d2;"
        "  color: white;"
        "  border: none;"
        "  border-radius: 18px;"
        "  padding: 8px 20px;"
        "  font-size: 14px;"
        "}"
        "QPushButton:hover {"
        "  background-color: #1565c0;"
        "}"
        "QPushButton:disabled {"
        "  background-color: #bbb;"
        "}"
    );
    connect(m_sendButton, &QPushButton::clicked, this, &ChatWidget::onSendClicked);

    m_micButton = new QPushButton("🎤", inputArea);
    m_micButton->setFixedSize(36, 36);
    m_micButton->setStyleSheet(
        "QPushButton {"
        "  background-color: #43a047;"
        "  color: white;"
        "  border: none;"
        "  border-radius: 18px;"
        "  font-size: 16px;"
        "}"
        "QPushButton:hover {"
        "  background-color: #2e7d32;"
        "}"
    );
    m_micButton->setToolTip("语音输入");
    connect(m_micButton, &QPushButton::clicked, this, &ChatWidget::onMicClicked);

    inputLayout->addWidget(m_inputField);
    inputLayout->addWidget(m_micButton);
    inputLayout->addWidget(m_sendButton);

    mainLayout->addWidget(inputArea);
}

void ChatWidget::scrollToBottom()
{
    QScrollBar *scrollBar = m_scrollArea->verticalScrollBar();
    scrollBar->setValue(scrollBar->maximum());
}

QWidget* ChatWidget::createMessageWidget(const QString &text, MessageType type)
{
    QWidget *widget = new QWidget();
    QHBoxLayout *layout = new QHBoxLayout(widget);
    layout->setContentsMargins(5, 5, 5, 5);

    QLabel *msgLabel = new QLabel(text);
    msgLabel->setWordWrap(true);
    msgLabel->setTextInteractionFlags(Qt::TextSelectableByMouse);

    QLabel *timeLabel = new QLabel(getCurrentTime());
    timeLabel->setStyleSheet("color: #999; font-size: 11px;");

    QString style;
    switch (type) {
    case MessageType::User:
        style = "background-color: #95ec69; border-radius: 10px; padding: 8px 12px; font-size: 14px; color: #000;";
        msgLabel->setStyleSheet(style);
        layout->addStretch();
        layout->addWidget(msgLabel);
        break;

    case MessageType::AI:
        style = "background-color: #ffffff; border: 1px solid #e0e0e0; border-radius: 10px; padding: 8px 12px; font-size: 14px; color: #333;";
        msgLabel->setStyleSheet(style);
        layout->addWidget(msgLabel);
        layout->addStretch();
        break;

    case MessageType::System:
        style = "background-color: #fff3cd; border-radius: 8px; padding: 6px 12px; font-size: 12px; color: #856404;";
        msgLabel->setStyleSheet(style);
        layout->addStretch();
        layout->addWidget(msgLabel);
        layout->addStretch();
        break;
    }

    return widget;
}

QString ChatWidget::getCurrentTime()
{
    return QDateTime::currentDateTime().toString("hh:mm");
}
