#ifndef TTSPROVIDER_H
#define TTSPROVIDER_H

#include <QObject>

/**
 * @brief TTS语音合成抽象基类
 *
 * 定义语音合成的通用接口，支持多种TTS引擎。
 * 通过纯虚函数强制子类实现核心功能，实现运行时多态。
 *
 * OOP知识点：
 * - 纯虚函数定义统一接口（多态）
 * - 虚析构函数确保正确释放资源（继承）
 * - 信号槽机制实现异步通知（封装）
 */
class TTSProvider : public QObject
{
    Q_OBJECT

public:
    explicit TTSProvider(QObject *parent = nullptr) : QObject(parent) {}
    virtual ~TTSProvider() {}

    // === 纯虚函数 - 子类必须实现 ===

    /// @brief 合成并播放语音
    /// @param text 要朗读的文本
    virtual void speak(const QString &text) = 0;

    /// @brief 停止当前播放
    virtual void stop() = 0;

    /// @brief 是否正在播报
    virtual bool isSpeaking() const = 0;

    /// @brief 获取服务名称
    /// @return 服务商标识（如"百度TTS"、"Mock"）
    virtual QString serviceName() const = 0;

    // === 虚函数 - 提供默认实现 ===

    /// @brief 设置认证令牌
    virtual void setToken(const QString &token) { Q_UNUSED(token); }

signals:
    /// 语音播放开始
    void speechStarted();

    /// 语音播放结束
    void speechFinished();

    /// 发生错误
    void errorOccurred(const QString &error);
};

#endif // TTSPROVIDER_H
