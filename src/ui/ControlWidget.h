#ifndef CONTROLWIDGET_H
#define CONTROLWIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>

/**
 * @brief 控制栏组件
 *
 * 聊天页面底部的快捷操作按钮区域。
 */
class ControlWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ControlWidget(QWidget *parent = nullptr);

    /// 更新状态指示器
    void setStatusText(const QString &text);
    void setListening(bool listening);

signals:
    void clearHistoryRequested();
    void newConversationRequested();
    void speechToggled(bool enabled);
    void listeningToggled(bool listening);

private:
    void setupUi();

    QLabel *m_statusLabel;
    QPushButton *m_speechBtn;
    QPushButton *m_listenBtn;
    bool m_speechEnabled;
    bool m_listening;
};

#endif // CONTROLWIDGET_H
