#include "ui/MainWindow.h"
#include "ui/StyleManager.h"
#include "utils/Logger.h"
#include "core/AppConfig.h"

#include <QApplication>

/**
 * @brief 应用程序入口
 *
 * 初始化日志系统、配置系统，创建主窗口并启动事件循环。
 */
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("数字人助手");
    app.setOrganizationName("ClassUnited");

    // 初始化日志系统
    Logger::instance()->init();
    Logger::instance()->info("Main", "应用程序启动");

    // 初始化配置
    AppConfig::instance();

    // 应用主题样式
    StyleManager::applyTheme(&app, "main");

    // 创建并显示主窗口
    MainWindow window;
    window.show();

    Logger::instance()->info("Main", "主窗口已显示");

    return app.exec();
}
