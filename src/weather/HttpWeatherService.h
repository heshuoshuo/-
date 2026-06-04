#ifndef HTTPWEATHERSERVICE_H
#define HTTPWEATHERSERVICE_H

#include "WeatherService.h"
#include <QNetworkAccessManager>
#include <functional>

/**
 * @brief 基于HTTP的天气服务中间层
 *
 * 封装HTTP网络请求的公共逻辑，包括：
 * - QNetworkAccessManager的创建和管理
 * - 网络请求发送和通用错误处理
 * - JSON响应解析辅助
 *
 * 子类只需实现具体的API调用和数据解析逻辑。
 *
 * OOP知识点：
 * - 继承：复用WeatherService接口，扩展HTTP能力
 * - protected成员：子类可访问网络管理器
 * - 模板方法模式：公共流程在父类，可变步骤在子类
 */
class HttpWeatherService : public WeatherService
{
    Q_OBJECT

public:
    explicit HttpWeatherService(QObject *parent = nullptr);
    ~HttpWeatherService() override;

protected:
    /// @brief 发送GET请求并连接响应回调
    /// @param request 网络请求对象
    /// @param callback 响应回调函数
    void sendRequest(const QNetworkRequest &request,
                     std::function<void(QNetworkReply*)> callback);

    QNetworkAccessManager *m_networkManager;
};

#endif // HTTPWEATHERSERVICE_H
