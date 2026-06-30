#include "ControlWidget.h"
#include <QHBoxLayout>

ControlWidget::ControlWidget(QWidget *parent)
    : QWidget(parent)
    , m_speechEnabled(true)
    , m_listening(false)
{
    setupUi();
}

void ControlWidget::setStatusText(const QString &text)
{
    m_statusLabel->setText(text);
}

void ControlWidget::setListening(bool listening)
{
    m_listening = listening;
    m_listenBtn->setText(m_listening ? "停止输入" : "语音输入");
    m_statusLabel->setText(m_listening ? "正在录音" : "就绪");
}

void ControlWidget::setupUi()
{
    setFixedHeight(40);

    QHBoxLayout *layout = new QHBoxLayout(this);
    layout->setContentsMargins(10, 5, 10, 5);

    QPushButton *clearBtn = new QPushButton("清空历史", this);
    clearBtn->setStyleSheet("QPushButton { border: 1px solid #ddd; border-radius: 4px; padding: 4px 12px; }"
                            "QPushButton:hover { background-color: #ffebee; color: #c62828; }");
    connect(clearBtn, &QPushButton::clicked, this, &ControlWidget::clearHistoryRequested);

    QPushButton *newBtn = new QPushButton("新对话", this);
    newBtn->setStyleSheet("QPushButton { border: 1px solid #ddd; border-radius: 4px; padding: 4px 12px; }"
                          "QPushButton:hover { background-color: #e8f5e9; color: #2e7d32; }");
    connect(newBtn, &QPushButton::clicked, this, &ControlWidget::newConversationRequested);

    m_speechBtn = new QPushButton("语音: 开", this);
    m_speechBtn->setStyleSheet("QPushButton { border: 1px solid #ddd; border-radius: 4px; padding: 4px 12px; }"
                               "QPushButton:hover { background-color: #e3f2fd; color: #1565c0; }");
    connect(m_speechBtn, &QPushButton::clicked, this, [this]() {
        m_speechEnabled = !m_speechEnabled;
        m_speechBtn->setText(m_speechEnabled ? "语音: 开" : "语音: 关");
        emit speechToggled(m_speechEnabled);
    });

    m_listenBtn = new QPushButton("语音输入", this);
    m_listenBtn->setStyleSheet("QPushButton { border: 1px solid #ddd; border-radius: 4px; padding: 4px 12px; }"
                                "QPushButton:hover { background-color: #fff3e0; color: #ef6c00; }");
    connect(m_listenBtn, &QPushButton::clicked, this, [this]() {
        m_listening = !m_listening;
        m_listenBtn->setText(m_listening ? "停止输入" : "语音输入");
        m_statusLabel->setText(m_listening ? "正在录音" : "就绪");
        emit listeningToggled(m_listening);
    });

    m_statusLabel = new QLabel("就绪", this);
    m_statusLabel->setStyleSheet("color: #999; font-size: 12px;");

    layout->addWidget(clearBtn);
    layout->addWidget(newBtn);
    layout->addWidget(m_speechBtn);
    layout->addWidget(m_listenBtn);
    layout->addStretch();
    layout->addWidget(m_statusLabel);
}
