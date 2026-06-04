#ifndef MOCKTTSPROVIDER_H
#define MOCKTTSPROVIDER_H

#include "TTSProvider.h"

/**
 * @brief 模拟TTS服务实现
 *
 * 不进行实际的语音合成，仅记录日志并模拟播放状态变化。
 * 用于UI开发和功能测试，无需网络和API令牌。
 *
 * OOP知识点：
 * - 继承重写：实现纯虚函数
 * - 多态：可替代真实TTS服务使用
 */
class MockTTSProvider : public TTSProvider
{
    Q_OBJECT

public:
    explicit MockTTSProvider(QObject *parent = nullptr);

    void speak(const QString &text) override;
    void stop() override;
    bool isSpeaking() const override;
    QString serviceName() const override;

private:
    bool m_speaking;
};

#endif // MOCKTTSPROVIDER_H
