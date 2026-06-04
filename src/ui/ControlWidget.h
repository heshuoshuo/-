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

signals:
    void clearHistoryRequested();
    void newConversationRequested();
    void speechToggled(bool enabled);

private:
    void setupUi();

    QLabel *m_statusLabel;
    QPushButton *m_speechBtn;
    bool m_speechEnabled;
};

#endif // CONTROLWIDGET_H
