#ifndef SUOLTTSSERVICE_H
#define SUOLTTSSERVICE_H

#include "HttpTTSService.h"

/**
 * @brief 搜了API TTS服务实现
 *
 * 通过api.suol.cc调用百度TTS接口，使用度雨萌邻家女孩语音。
 * 继承HttpTTSService复用HTTP请求和音频播放逻辑。
 *
 * OOP知识点：
 * - 继承：复用父类的网络和音频播放能力
 * - 纯虚函数实现：只需实现buildUrl()构建特定API请求
 * - 封装：隐藏API地址和参数细节
 */
class SuolTTSService : public HttpTTSService
{
    Q_OBJECT

public:
    explicit SuolTTSService(QObject *parent = nullptr);

    void setToken(const QString &token) override;
    QString serviceName() const override;

protected:
    QUrl buildUrl(const QString &text) override;

private:
    QString m_token;
};

#endif // SUOLTTSSERVICE_H
