#ifndef WEATHERSERVICEFACTORY_H
#define WEATHERSERVICEFACTORY_H

#include <QObject>
#include <QStringList>

class WeatherService;

/**
 * @brief 天气服务工厂类
 *
 * 工厂模式：根据配置创建不同的天气服务实例。
 * 与AIClientFactory保持一致的设计风格。
 *
 * OOP知识点：
 * - 工厂模式：统一对象创建接口
 * - 多态：返回基类指针，调用方无需关心具体实现
 */
class WeatherServiceFactory
{
public:
    /// 根据服务商名称创建天气服务
    /// @param provider 服务商名称（"QWeather"）
    /// @param parent 父QObject
    /// @return 天气服务实例（调用方拥有所有权）
    static WeatherService* createService(const QString &provider,
                                         QObject *parent = nullptr);

    /// 获取支持的服务商列表
    static QStringList supportedProviders();
};

#endif // WEATHERSERVICEFACTORY_H
