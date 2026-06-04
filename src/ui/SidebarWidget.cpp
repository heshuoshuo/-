#include "SidebarWidget.h"
#include <QButtonGroup>

SidebarWidget::SidebarWidget(QWidget *parent)
    : QWidget(parent)
    , m_activeIndex(0)
{
    setupUi();
}

void SidebarWidget::setActivePage(int index)
{
    if (index < 0 || index >= m_buttons.size()) return;

    m_activeIndex = index;
    for (int i = 0; i < m_buttons.size(); ++i) {
        m_buttons[i]->setChecked(i == index);
    }
}

void SidebarWidget::setupUi()
{
    setFixedWidth(60);

    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(5, 10, 5, 10);
    layout->setSpacing(5);

    QStringList labels = {"聊天", "音乐", "天气", "设置"};
    QButtonGroup *group = new QButtonGroup(this);
    group->setExclusive(true);

    for (int i = 0; i < labels.size(); ++i) {
        QPushButton *btn = new QPushButton(labels[i], this);
        btn->setCheckable(true);
        btn->setFixedSize(50, 50);
        btn->setStyleSheet(
            "QPushButton {"
            "  border: none;"
            "  border-radius: 8px;"
            "  font-size: 12px;"
            "  background-color: transparent;"
            "  color: #666;"
            "}"
            "QPushButton:checked {"
            "  background-color: #e3f2fd;"
            "  color: #1976d2;"
            "  font-weight: bold;"
            "}"
            "QPushButton:hover {"
            "  background-color: #f5f5f5;"
            "}"
        );

        group->addButton(btn, i);
        layout->addWidget(btn);
        m_buttons.append(btn);

        connect(btn, &QPushButton::clicked, this, [this, i]() {
            setActivePage(i);
            emit pageSelected(i);
        });
    }

    layout->addStretch();

    // 默认选中第一个
    if (!m_buttons.isEmpty()) {
        m_buttons[0]->setChecked(true);
    }
}
