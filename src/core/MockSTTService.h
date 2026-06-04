#ifndef MOCKSTTSERVICE_H
#define MOCKSTTSERVICE_H

#include "STTService.h"

/**
 * @brief 模拟语音识别服务实现
 *
 * 不进行实际的语音识别，返回预设的模拟结果。
 * 用于UI开发和功能测试，无需麦克风和网络。
 *
 * OOP知识点：
 * - 继承重写：实现纯虚函数
 * - 多态：可替代真实语音识别服务使用
 */
class MockSTTService : public STTService
{
    Q_OBJECT

public:
    explicit MockSTTService(QObject *parent = nullptr);

    void startListening() override;
    void stopListening() override;
    bool isListening() const override;
    QString serviceName() const override;

private:
    bool m_listening;
};

#endif // MOCKSTTSERVICE_H
