#ifndef AVATARWIDGET_H
#define AVATARWIDGET_H

#include <QLabel>
#include <QMovie>
#include <QTimer>
#include <QPropertyAnimation>
#include <QGraphicsOpacityEffect>

/**
 * @brief 数字人形象组件
 *
 * 使用QLabel + QMovie显示GIF动画。
 * 支持动画之间的交叉淡入淡出过渡效果（200-300ms）。
 *
 * OOP知识点：
 * - 继承QLabel，重写事件处理
 * - 使用Qt动画框架实现过渡效果
 */
class AvatarWidget : public QLabel
{
    Q_OBJECT
    Q_PROPERTY(double opacity READ opacity WRITE setOpacity)

public:
    explicit AvatarWidget(QWidget *parent = nullptr);
    ~AvatarWidget();

    /// 设置并播放GIF动画
    void setAnimation(QMovie *movie);

    /// 设置静态图片
    void setStaticImage(const QPixmap &pixmap);

    /// 在两个动画之间执行交叉淡入淡出
    void startTransition(QMovie *oldMovie, QMovie *newMovie, int durationMs = 250);

    /// 获取/设置不透明度（用于过渡动画）
    double opacity() const;
    void setOpacity(double value);

protected:
    void resizeEvent(QResizeEvent *event) override;

private:
    /// 缩放GIF以适应组件大小
    void scaleMovie();

    QMovie *m_currentMovie;              ///< 当前播放的动画
    QGraphicsOpacityEffect *m_opacityEffect;  ///< 不透明度效果
    QPropertyAnimation *m_fadeAnimation;  ///< 淡入淡出动画
    double m_opacity;                     ///< 当前不透明度
};

#endif // AVATARWIDGET_H
