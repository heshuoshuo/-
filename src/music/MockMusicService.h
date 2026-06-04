#ifndef MOCKMUSICSERVICE_H
#define MOCKMUSICSERVICE_H

#include "MusicService.h"

/**
 * @brief 模拟音乐服务实现
 *
 * 提供预设的歌曲数据，用于UI开发和功能测试。
 * 后续可替换为SuolMusicService等真实API实现。
 *
 * OOP知识点：继承重写，实现纯虚函数
 */
class MockMusicService : public MusicService
{
    Q_OBJECT

public:
    explicit MockMusicService(QObject *parent = nullptr);
    ~MockMusicService() override;

    // === 实现MusicService纯虚函数 ===
    void search(const QString &keyword, int limit = 20) override;
    void getPlayUrl(const QString &trackId) override;
    QString serviceName() const override;

private:
    /// 初始化模拟歌曲数据
    void initMockData();

    QList<MusicTrack> m_mockTracks;  ///< 模拟歌曲列表
};

#endif // MOCKMUSICSERVICE_H
