#include "StyleManager.h"
#include "Logger.h"
#include <QFile>
#include <QTextStream>

StyleManager::StyleManager(QObject *parent)
    : QObject(parent)
{
}

void StyleManager::applyTheme(QApplication *app, const QString &themeName)
{
    QString style = loadStyleSheet(":/styles/" + themeName + ".qss");
    if (!style.isEmpty()) {
        app->setStyleSheet(style);
        Logger::instance()->info("StyleManager", "主题已应用: " + themeName);
    } else {
        Logger::instance()->warning("StyleManager",
            "主题文件未找到，使用默认样式: " + themeName);
    }
}

QString StyleManager::loadStyleSheet(const QString &fileName)
{
    QFile file(fileName);
    if (!file.open(QFile::ReadOnly | QFile::Text)) {
        return QString();
    }
    QTextStream stream(&file);
    return stream.readAll();
}
