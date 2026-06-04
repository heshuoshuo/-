#ifndef STYLEMANAGER_H
#define STYLEMANAGER_H

#include <QObject>
#include <QApplication>

/**
 * @brief 样式管理器
 *
 * 负责加载和应用QSS样式表，支持主题切换。
 */
class StyleManager : public QObject
{
    Q_OBJECT

public:
    explicit StyleManager(QObject *parent = nullptr);

    /// 应用主题样式
    static void applyTheme(QApplication *app, const QString &themeName = "main");

    /// 从资源文件加载样式表
    static QString loadStyleSheet(const QString &fileName);
};

#endif // STYLEMANAGER_H
