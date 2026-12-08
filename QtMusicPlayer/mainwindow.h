#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <QTimer>
#include <QStringList>
#include <vector>
#include "mplayer.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_listBtn_clicked();

    // 接收歌曲列表窗口传递的歌曲路径
    void onSongSelected(const QString &songPath);

    // 接收 MPlayer 输出信息
    void onMPlayerOutput(const QString &output);

    // 播放/暂停按钮
    void on_playBtn_clicked();

    // 处理进度条拖动完成
    void on_progressSlider_sliderReleased();

    // 处理音量滑动条变化
    void on_volumeSlider_valueChanged(int value);

    void on_backBtn_clicked();
    void on_nextBtn_clicked();

private:
    Ui::MainWindow *ui;

    // 保存当前选择的歌曲路径
    QString currentSongPath;

    // 保存当前歌曲的总时长，单位：秒
    int totalTime;

    // 当前是否处于暂停状态
    bool isPaused;

    bool isAutoNextTriggered;

    // 定时查询播放进度
    QTimer *timer;

    // MPlayer播放器对象
    MPlayer *player;

    // 保存 MPlayer 输出信息
    QString mplayerOutputBuffer;

    // 保存歌曲列表
    QStringList songList;

    // 保存当前歌曲在列表中的索引
    int currentSongIndex;

    int currentVolume;  // 保存当前音量

    // 保存歌词时间和歌词内容
    struct LyricItem
    {
        int time;       // 歌词时间，单位：毫秒
        QString text;   // 歌词内容
    };

    // 保存解析后的歌词列表
    std::vector<LyricItem> lyricList;

    // 加载并解析LRC歌词文件
    void loadLyrics(const QString &songPath);

    // 根据当前播放时间更新歌词
    void updateLyrics(int currentTime);
};

#endif // MAINWINDOW_H
