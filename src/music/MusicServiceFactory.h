#ifndef MUSICSERVICEFACTORY_H
#define MUSICSERVICEFACTORY_H

#include <QObject>
#include <QStringList>

class MusicService;

/**
 * @brief 音乐服务工厂类
 *
 * 工厂模式：根据配置创建不同的音乐服务实例。
 * 与AIClientFactory保持一致的设计风格。
 *
 * OOP知识点：
 * - 工厂模式：统一对象创建接口
 * - 多态：返回基类指针，调用方无需关心具体实现
 */
class MusicServiceFactory
{
public:
    /// 根据服务商名称创建音乐服务
    /// @param provider 服务商名称（"QQ"、"Netease"）
    /// @param token API认证令牌
    /// @param parent 父QObject
    /// @return 音乐服务实例（调用方拥有所有权）
    static MusicService* createService(const QString &provider,
                                       const QString &token = QString(),
                                       QObject *parent = nullptr);

    /// 获取支持的服务商列表
    static QStringList supportedProviders();
};

#endif // MUSICSERVICEFACTORY_H
