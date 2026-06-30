#ifndef TTSSERVICEFACTORY_H
#define TTSSERVICEFACTORY_H

#include <QObject>
#include <QStringList>

class TTSService;

/**
 * @brief TTS服务工厂类
 *
 * 工厂模式：根据配置创建不同的TTS服务实例。
 * 统一对象创建入口，调用方无需关心具体实现类。
 *
 * OOP知识点：
 * - 工厂模式：封装对象创建过程
 * - 多态：返回基类指针，支持运行时替换
 */
class TTSServiceFactory
{
public:
    /// 根据服务商名称创建TTS服务
    /// @param provider 服务商名称（支持 "Suol"）
    /// @param parent 父QObject
    /// @return TTS服务实例（调用方拥有所有权），不支持的服务商返回 nullptr
    static TTSService* createProvider(const QString &provider,
                                       QObject *parent = nullptr);

    /// 获取支持的服务商列表
    static QStringList supportedProviders();
};

#endif // TTSSERVICEFACTORY_H
