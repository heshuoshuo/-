#ifndef STTSERVICE_H
#define STTSERVICE_H

#include <QObject>

/**
 * @brief 语音识别抽象基类
 *
 * 定义语音识别（Speech-to-Text）的通用接口。
 * 子类实现具体的语音识别引擎（如百度、讯飞等）。
 *
 * OOP知识点：
 * - 纯虚函数定义统一接口（多态）
 * - 虚析构函数确保正确释放资源（继承）
 * - 信号槽机制实现异步通知（封装）
 */
class STTService : public QObject
{
    Q_OBJECT

public:
    explicit STTService(QObject *parent = nullptr) : QObject(parent) {}
    virtual ~STTService() {}

    // === 纯虚函数 - 子类必须实现 ===

    /// @brief 开始语音识别
    virtual void startListening() = 0;

    /// @brief 停止语音识别
    virtual void stopListening() = 0;

    /// @brief 是否正在识别
    virtual bool isListening() const = 0;

    /// @brief 获取服务名称
    /// @return 服务商标识（如"百度语音"、"Mock"）
    virtual QString serviceName() const = 0;

    // === 虚函数 - 提供默认实现 ===

    /// @brief 设置认证令牌
    virtual void setToken(const QString &token) { Q_UNUSED(token); }

signals:
    /// 识别结果就绪
    void speechRecognized(const QString &text);

    /// 识别状态变化
    void listeningStateChanged(bool listening);

    /// 发生错误
    void errorOccurred(const QString &error);
};

#endif // STTSERVICE_H
