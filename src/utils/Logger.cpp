#include "Logger.h"
#include <QCoreApplication>
#include <QDateTime>
#include <QDebug>
#include <QStandardPaths>
#include <QDir>
#include <QRegularExpression>
#include <QList>

namespace {
QString redactSecrets(QString text)
{
    const QList<QRegularExpression> patterns = {
        QRegularExpression(R"((Authorization\s*:\s*Bearer\s+)[^\s&]+)", QRegularExpression::CaseInsensitiveOption),
        QRegularExpression(R"(((?:access_token|m_token|token|apikey|apiKey|key|password|secret)\s*[=:]\s*)[^\s&]+)", QRegularExpression::CaseInsensitiveOption)
    };

    for (const auto &pattern : patterns) {
        text.replace(pattern, R"(\1[REDACTED])");
    }

    return text;
}
}

Logger* Logger::s_instance = nullptr;

Logger::Logger(QObject *parent)
    : QObject(parent)
{
}

Logger::~Logger()
{
    if (m_logFile.isOpen()) {
        m_fileStream.flush();
        m_logFile.close();
    }
}

Logger* Logger::instance()
{
    if (!s_instance) {
        s_instance = new Logger();
    }
    return s_instance;
}

void Logger::init(const QString &logFilePath)
{
    QMutexLocker locker(&m_mutex);

    QString path = logFilePath;
    if (path.isEmpty()) {
        QString appDataDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
        QDir().mkpath(appDataDir);
        path = appDataDir + "/app.log";
    }

    m_logFile.setFileName(path);
    if (m_logFile.open(QIODevice::WriteOnly | QIODevice::Append)) {
        m_fileStream.setDevice(&m_logFile);
    }

    qInstallMessageHandler(messageHandler);
}

void Logger::setMinLevel(Level level)
{
    m_minLevel = level;
}

void Logger::log(Level level, const QString &category, const QString &message)
{
    if (level < m_minLevel) return;

    QMutexLocker locker(&m_mutex);

    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");
    QString safeMessage = redactSecrets(message);
    QString formatted = QString("[%1] [%2] %3: %4")
                            .arg(timestamp, levelString(level), category, safeMessage);

    // 输出到控制台
    fprintf(stderr, "%s\n", formatted.toLocal8Bit().constData());

    // 输出到文件
    if (m_logFile.isOpen()) {
        m_fileStream << formatted << "\n";
        m_fileStream.flush();
    }
}

void Logger::debug(const QString &category, const QString &message)
{
    log(Debug, category, message);
}

void Logger::info(const QString &category, const QString &message)
{
    log(Info, category, message);
}

void Logger::warning(const QString &category, const QString &message)
{
    log(Warning, category, message);
}

void Logger::error(const QString &category, const QString &message)
{
    log(Error, category, message);
}

void Logger::messageHandler(QtMsgType type, const QMessageLogContext &context, const QString &msg)
{
    Level level;
    switch (type) {
    case QtDebugMsg:    level = Debug; break;
    case QtInfoMsg:     level = Info; break;
    case QtWarningMsg:  level = Warning; break;
    case QtCriticalMsg: level = Error; break;
    case QtFatalMsg:    level = Error; break;
    }

    QString category = context.category ? QString(context.category) : "General";
    instance()->log(level, category, msg);
}

QString Logger::levelString(Level level) const
{
    switch (level) {
    case Debug:   return "DEBUG";
    case Info:    return "INFO ";
    case Warning: return "WARN ";
    case Error:   return "ERROR";
    }
    return "UNKNOWN";
}
