#ifndef STTSERVICEFACTORY_H
#define STTSERVICEFACTORY_H

#include <QObject>
#include <QStringList>

class STTService;

/**
 * @brief 语音识别服务工厂类
 *
 * 工厂模式：根据配置创建不同的语音识别服务实例。
 *
 * OOP知识点：
 * - 工厂模式：封装对象创建过程
 * - 多态：返回基类指针，支持运行时替换
 */
class STTServiceFactory
{
public:
    /// 根据服务商名称创建语音识别服务
    /// @param provider 服务商名称（支持 "Suol"）
    /// @param parent 父QObject
    /// @return 语音识别服务实例（调用方拥有所有权），不支持的服务商返回 nullptr
    static STTService* createService(const QString &provider,
                                     QObject *parent = nullptr);

    /// 获取支持的服务商列表
    static QStringList supportedProviders();
};

#endif // STTSERVICEFACTORY_H
