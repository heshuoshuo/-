#ifndef LOGGER_H
#define LOGGER_H

#include <QObject>
#include <QString>
#include <QFile>
#include <QTextStream>
#include <QMutex>

/**
 * @brief 日志工具类 - 单例模式
 *
 * 提供统一的日志输出接口，支持同时输出到控制台和文件。
 * 使用Qt的消息处理机制，接管qDebug/qWarning/qCritical等输出。
 */
class Logger : public QObject
{
    Q_OBJECT

public:
    enum Level {
        Debug,
        Info,
        Warning,
        Error
    };

    /// 获取单例实例
    static Logger* instance();

    /// 初始化日志系统，指定日志文件路径
    void init(const QString &logFilePath = QString());

    /// 设置最低日志级别
    void setMinLevel(Level level);

    /// 日志输出方法
    void log(Level level, const QString &category, const QString &message);
    void debug(const QString &category, const QString &message);
    void info(const QString &category, const QString &message);
    void warning(const QString &category, const QString &message);
    void error(const QString &category, const QString &message);

private:
    explicit Logger(QObject *parent = nullptr);
    ~Logger();

    static void messageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg);
    QString levelString(Level level) const;

    static Logger *s_instance;
    QFile m_logFile;
    QTextStream m_fileStream;
    QMutex m_mutex;
    Level m_minLevel = Debug;
};

#endif // LOGGER_H
