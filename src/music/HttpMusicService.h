#ifndef HTTPMUSICSERVICE_H
#define HTTPMUSICSERVICE_H

#include "MusicService.h"
#include <QNetworkAccessManager>

/**
 * @brief 基于HTTP的音乐服务中间层
 *
 * 封装HTTP网络请求的公共逻辑，包括：
 * - QNetworkAccessManager的创建和管理
 * - 网络请求发送
 * - 通用的错误处理和JSON响应解析
 *
 * 子类只需实现具体的URL构建和JSON解析逻辑。
 *
 * OOP知识点：
 * - 继承：复用MusicService接口，扩展HTTP能力
 * - protected成员：子类可访问网络管理器和辅助方法
 * - 模板方法模式：公共流程在父类，可变步骤在子类
 */
class HttpMusicService : public MusicService
{
    Q_OBJECT

public:
    explicit HttpMusicService(QObject *parent = nullptr);

protected:
    /// @brief 发送GET请求
    /// @param request 网络请求对象
    void sendGetRequest(const QNetworkRequest &request);

    /// @brief 发送POST请求
    /// @param request 网络请求对象
    /// @param data POST数据
    void sendPostRequest(const QNetworkRequest &request, const QByteArray &data);

    /// @brief 解析网络响应（子类实现具体的JSON解析逻辑）
    /// @param reply 网络响应对象
    /// @return 解析是否成功
    virtual bool parseReply(QNetworkReply *reply) = 0;

    QNetworkAccessManager *m_networkManager;

private slots:
    void onReplyFinished(QNetworkReply *reply);
};

#endif // HTTPMUSICSERVICE_H
