#include "AvatarWidget.h"
#include "Logger.h"
#include <QResizeEvent>
#include <QPixmap>

AvatarWidget::AvatarWidget(QWidget *parent)
    : QLabel(parent)
    , m_currentMovie(nullptr)
    , m_fadeAnimation(nullptr)
    , m_opacity(1.0)
{
    // 设置不透明度效果
    m_opacityEffect = new QGraphicsOpacityEffect(this);
    m_opacityEffect->setOpacity(m_opacity);
    setGraphicsEffect(m_opacityEffect);

    // 设置默认外观
    setMinimumSize(200, 200);
    setAlignment(Qt::AlignCenter);
    setStyleSheet("background-color: #f0f4f8; border-radius: 10px;");
    setScaledContents(false);

    Logger::instance()->info("AvatarWidget", "数字人形象组件初始化完成");
}

AvatarWidget::~AvatarWidget()
{
    if (m_fadeAnimation) {
        m_fadeAnimation->stop();
    }
}

void AvatarWidget::setAnimation(QMovie *movie)
{
    if (!movie || !movie->isValid()) {
        setText("数字人");
        return;
    }

    // 停止旧动画（但不删除，由GifResourceCache管理）
    if (m_currentMovie && m_currentMovie != movie) {
        m_currentMovie->stop();
        disconnect(m_currentMovie, nullptr, this, nullptr);
    }

    m_currentMovie = movie;

    // 连接帧更新信号，实现自动缩放
    connect(movie, &QMovie::frameChanged, this, [this](int frameNumber) {
        Q_UNUSED(frameNumber)
        scaleMovie();
    });

    movie->start();

    // 等待第一帧就绪后显示
    QTimer::singleShot(100, this, [this]() {
        if (m_currentMovie) {
            scaleMovie();
        }
    });
}

void AvatarWidget::setStaticImage(const QPixmap &pixmap)
{
    if (pixmap.isNull()) return;

    // 停止旧动画
    if (m_currentMovie) {
        m_currentMovie->stop();
        disconnect(m_currentMovie, nullptr, this, nullptr);
        m_currentMovie = nullptr;
    }

    // 缩放并显示静态图片
    QSize availableSize = size() - QSize(20, 20);
    QPixmap scaled = pixmap.scaled(availableSize,
        Qt::KeepAspectRatio, Qt::SmoothTransformation);
    QLabel::setPixmap(scaled);
}

void AvatarWidget::startTransition(QMovie *oldMovie, QMovie *newMovie, int durationMs)
{
    if (!newMovie) return;

    // 停止之前的动画
    if (m_fadeAnimation) {
        m_fadeAnimation->stop();
        delete m_fadeAnimation;
    }

    // 创建淡出动画
    m_fadeAnimation = new QPropertyAnimation(m_opacityEffect, "opacity", this);
    m_fadeAnimation->setDuration(durationMs / 2);
    m_fadeAnimation->setStartValue(1.0);
    m_fadeAnimation->setEndValue(0.0);

    connect(m_fadeAnimation, &QPropertyAnimation::finished, this, [this, newMovie, durationMs]() {
        // 淡出完成后，切换动画并淡入
        setAnimation(newMovie);

        QPropertyAnimation *fadeIn = new QPropertyAnimation(m_opacityEffect, "opacity", this);
        fadeIn->setDuration(durationMs / 2);
        fadeIn->setStartValue(0.0);
        fadeIn->setEndValue(1.0);
        fadeIn->start(QAbstractAnimation::DeleteWhenStopped);

        Logger::instance()->info("AvatarWidget", "过渡动画完成");
    });

    m_fadeAnimation->start();
}

double AvatarWidget::opacity() const
{
    return m_opacity;
}

void AvatarWidget::setOpacity(double value)
{
    m_opacity = value;
    m_opacityEffect->setOpacity(value);
}

void AvatarWidget::resizeEvent(QResizeEvent *event)
{
    QLabel::resizeEvent(event);
    scaleMovie();
}

void AvatarWidget::scaleMovie()
{
    if (!m_currentMovie || !m_currentMovie->isValid()) return;

    QPixmap currentFrame = m_currentMovie->currentPixmap();
    if (currentFrame.isNull()) return;

    // 保持宽高比缩放，留出边距
    QSize availableSize = size() - QSize(20, 20);
    QPixmap scaled = currentFrame.scaled(availableSize,
        Qt::KeepAspectRatio, Qt::SmoothTransformation);

    QLabel::setPixmap(scaled);
}
