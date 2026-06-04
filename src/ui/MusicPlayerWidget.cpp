#include "MusicPlayerWidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>

MusicPlayerWidget::MusicPlayerWidget(QWidget *parent)
    : QWidget(parent)
    , m_isPlaying(false)
    , m_isDragging(false)
{
    setupUi();
}

void MusicPlayerWidget::showSearchResults(const QList<MusicTrack> &tracks)
{
    m_tracks = tracks;
    m_trackList->clear();

    for (int i = 0; i < tracks.size(); ++i) {
        const MusicTrack &t = tracks[i];
        QString itemText = QString("%1 - %2 [%3]")
            .arg(t.title(), t.artist(), t.formattedDuration());
        m_trackList->addItem(itemText);
    }
}

void MusicPlayerWidget::updatePlaybackState(bool isPlaying)
{
    m_isPlaying = isPlaying;
    m_playPauseBtn->setText(isPlaying ? "暂停" : "播放");
}

void MusicPlayerWidget::updateCurrentTrack(const MusicTrack &track)
{
    m_trackInfoLabel->setText(QString("%1 - %2").arg(track.title(), track.artist()));
}

void MusicPlayerWidget::updateProgress(qint64 position, qint64 duration)
{
    if (m_isDragging) return;

    m_progressSlider->setMaximum(duration);
    m_progressSlider->setValue(position);

    // 更新时间标签
    auto formatTime = [](qint64 ms) -> QString {
        int sec = ms / 1000;
        return QString("%1:%2").arg(sec / 60, 2, 10, QChar('0'))
                               .arg(sec % 60, 2, 10, QChar('0'));
    };
    m_timeLabel->setText(QString("%1 / %2").arg(formatTime(position), formatTime(duration)));
}

void MusicPlayerWidget::setupUi()
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 20, 20, 20);
    mainLayout->setSpacing(15);

    // 搜索栏
    QHBoxLayout *searchLayout = new QHBoxLayout();
    m_searchField = new QLineEdit(this);
    m_searchField->setPlaceholderText("搜索歌曲...");
    m_searchField->setStyleSheet("QLineEdit { border: 1px solid #ddd; border-radius: 15px; padding: 8px 15px; }");
    connect(m_searchField, &QLineEdit::returnPressed, this, [this]() {
        emit searchRequested(m_searchField->text());
    });

    QPushButton *searchBtn = new QPushButton("搜索", this);
    searchBtn->setStyleSheet("QPushButton { background-color: #1976d2; color: white; border: none; border-radius: 15px; padding: 8px 20px; }");
    connect(searchBtn, &QPushButton::clicked, this, [this]() {
        emit searchRequested(m_searchField->text());
    });

    searchLayout->addWidget(m_searchField);
    searchLayout->addWidget(searchBtn);
    mainLayout->addLayout(searchLayout);

    // 歌曲列表
    m_trackList = new QListWidget(this);
    m_trackList->setStyleSheet("QListWidget { border: 1px solid #eee; border-radius: 8px; }"
                               "QListWidget::item { padding: 8px; border-bottom: 1px solid #f0f0f0; }"
                               "QListWidget::item:hover { background-color: #f5f5f5; }"
                               "QListWidget::item:selected { background-color: #e3f2fd; }");
    connect(m_trackList, &QListWidget::doubleClicked, this, [this](const QModelIndex &index) {
        emit playRequested(index.row());
    });
    mainLayout->addWidget(m_trackList);

    // 当前曲目信息
    m_trackInfoLabel = new QLabel("未在播放", this);
    m_trackInfoLabel->setStyleSheet("font-size: 16px; font-weight: bold; color: #333;");
    m_trackInfoLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(m_trackInfoLabel);

    // 进度条
    QHBoxLayout *progressLayout = new QHBoxLayout();
    m_progressSlider = new QSlider(Qt::Horizontal, this);
    m_progressSlider->setStyleSheet("QSlider::groove:horizontal { height: 4px; background: #ddd; border-radius: 2px; }"
                                    "QSlider::handle:horizontal { width: 14px; margin: -5px 0; background: #1976d2; border-radius: 7px; }");
    connect(m_progressSlider, &QSlider::sliderPressed, this, [this]() { m_isDragging = true; });
    connect(m_progressSlider, &QSlider::sliderReleased, this, [this]() {
        m_isDragging = false;
        emit seekRequested(m_progressSlider->value());
    });

    m_timeLabel = new QLabel("00:00 / 00:00", this);
    m_timeLabel->setStyleSheet("color: #666; font-size: 12px;");

    progressLayout->addWidget(m_progressSlider);
    progressLayout->addWidget(m_timeLabel);
    mainLayout->addLayout(progressLayout);

    // 播放控制按钮
    QHBoxLayout *controlsLayout = new QHBoxLayout();
    controlsLayout->setAlignment(Qt::AlignCenter);

    auto createControlBtn = [this](const QString &text) -> QPushButton* {
        QPushButton *btn = new QPushButton(text, this);
        btn->setFixedSize(60, 36);
        btn->setStyleSheet("QPushButton { border: 1px solid #ddd; border-radius: 18px; }"
                           "QPushButton:hover { background-color: #e3f2fd; }");
        return btn;
    };

    m_prevBtn = createControlBtn("上一首");
    m_playPauseBtn = createControlBtn("播放");
    m_nextBtn = createControlBtn("下一首");

    m_playPauseBtn->setStyleSheet("QPushButton { background-color: #1976d2; color: white; border: none; border-radius: 18px; }"
                                  "QPushButton:hover { background-color: #1565c0; }");

    connect(m_prevBtn, &QPushButton::clicked, this, &MusicPlayerWidget::prevRequested);
    connect(m_playPauseBtn, &QPushButton::clicked, this, [this]() {
        if (m_isPlaying) emit pauseRequested();
        else emit resumeRequested();
    });
    connect(m_nextBtn, &QPushButton::clicked, this, &MusicPlayerWidget::nextRequested);

    controlsLayout->addWidget(m_prevBtn);
    controlsLayout->addWidget(m_playPauseBtn);
    controlsLayout->addWidget(m_nextBtn);
    mainLayout->addLayout(controlsLayout);

    // 音量控制
    QHBoxLayout *volumeLayout = new QHBoxLayout();
    QLabel *volumeIcon = new QLabel("音量", this);
    m_volumeSlider = new QSlider(Qt::Horizontal, this);
    m_volumeSlider->setRange(0, 100);
    m_volumeSlider->setValue(50);
    m_volumeSlider->setStyleSheet("QSlider::groove:horizontal { height: 3px; background: #ddd; }"
                                  "QSlider::handle:horizontal { width: 10px; margin: -4px 0; background: #666; border-radius: 5px; }");
    connect(m_volumeSlider, &QSlider::valueChanged, this, &MusicPlayerWidget::volumeChanged);

    volumeLayout->addWidget(volumeIcon);
    volumeLayout->addWidget(m_volumeSlider);
    mainLayout->addLayout(volumeLayout);
}
