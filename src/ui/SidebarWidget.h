#ifndef SIDEBARWIDGET_H
#define SIDEBARWIDGET_H

#include <QWidget>
#include <QPushButton>
#include <QVBoxLayout>

/**
 * @brief 侧边导航栏组件
 *
 * 垂直排列的导航按钮，用于切换主界面的不同页面。
 */
class SidebarWidget : public QWidget
{
    Q_OBJECT

public:
    explicit SidebarWidget(QWidget *parent = nullptr);

    /// 设置当前活跃页面
    void setActivePage(int index);

signals:
    /// 页面选择信号
    void pageSelected(int pageIndex);

private:
    void setupUi();

    QList<QPushButton*> m_buttons;
    int m_activeIndex;
};

#endif // SIDEBARWIDGET_H
