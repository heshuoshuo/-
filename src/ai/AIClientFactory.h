#ifndef AICLIENTFACTORY_H
#define AICLIENTFACTORY_H

#include <QObject>
#include <QStringList>

class AIClient;

/**
 * @brief AI客户端工厂类
 *
 * 工厂模式：根据配置创建不同的AI客户端实例。
 * 扩展新AI服务时只需添加新的子类和工厂注册。
 *
 * OOP知识点：工厂模式、多态
 */
class AIClientFactory : public QObject
{
    Q_OBJECT

public:
    explicit AIClientFactory(QObject *parent = nullptr);

    /// 根据服务商名称创建客户端
    static AIClient* createClient(const QString &provider, QObject *parent = nullptr);

    /// 获取支持的服务商列表
    static QStringList supportedProviders();
};

#endif // AICLIENTFACTORY_H
