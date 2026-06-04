#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>
#include <QLabel>

class DigitalHuman;
class SidebarWidget;
class ChatWidget;
class AvatarWidget;
class MusicPlayerWidget;
class WeatherWidget;
class SettingsWidget;
class ControlWidget;

/**
 * @brief 主窗口
 *
 * 应用程序的顶层窗口，组装所有子模块。
 * 左侧侧边导航栏，右侧QStackedWidget切换不同页面。
 */
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onPageSelected(int index);
    void onSettingsChanged();

private:
    void setupUi();
    void setupConnections();
    void loadSettings();

    DigitalHuman *m_digitalHuman;

    // UI组件
    SidebarWidget *m_sidebar;
    QStackedWidget *m_stackedWidget;
    ChatWidget *m_chatWidget;
    AvatarWidget *m_avatarWidget;
    MusicPlayerWidget *m_musicWidget;
    WeatherWidget *m_weatherWidget;
    SettingsWidget *m_settingsWidget;
    ControlWidget *m_controlWidget;

    // 状态栏
    QLabel *m_statusLabel;
};

#endif // MAINWINDOW_H
