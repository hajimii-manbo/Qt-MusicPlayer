#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "songlistdialog.h"

#include <QFileInfo>
#include <QDebug>
#include <QRegularExpression>
#include <QtMath>
#include <QFile>
#include <QTextStream>
#include <algorithm>


MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    totalTime = 0;
    isPaused = false;
    isAutoNextTriggered = false;

    // 初始化播放器指针
    player = nullptr;

    // 保存初始音量
    currentVolume = 20;

    // 设置音量范围为0~100
    ui->volumeSlider->setRange(0, 100);

    // 设置初始音量为
    ui->volumeSlider->setValue(currentVolume);
    // 创建定时器
    timer = new QTimer(this);
    // 初始化当前歌曲索引
    currentSongIndex = -1;

    // 每隔1秒查询一次播放进度
    connect(timer, &QTimer::timeout, this, [=]() {
        if (!currentSongPath.isEmpty() && !isPaused) {
            player->sendCommand("get_time_pos");
        }
    });

    // 用户开始拖动进度条时，暂停定时查询
    connect(ui->progressSlider, &QSlider::sliderPressed,
            this, [=]() {
        timer->stop();
    });
    player = new MPlayer;

    // 点击退出按钮，关闭主窗口
    connect(ui->exitBtn, &QPushButton::clicked,
            this, &MainWindow::close);


    // 启动定时器
    timer->start(1000);
}

MainWindow::~MainWindow()
{
    // 关闭MPlayer
    delete player;

    delete ui;
}

void MainWindow::on_listBtn_clicked()
{
    SongListDialog dialog(this);

    // 获取歌曲列表
    songList = dialog.getSongList();

    // 连接歌曲选择信号
    connect(&dialog, &SongListDialog::songSelected,
            this, &MainWindow::onSongSelected);

    // 显示歌曲列表窗口
    dialog.exec();
}

// 加载并解析LRC歌词文件
void MainWindow::loadLyrics(const QString &songPath)
{
    // 清空之前的歌词
    lyricList.clear();

    // 获取歌曲文件信息
    QFileInfo fileInfo(songPath);

    // 获取同名LRC文件路径
    QString lyricPath = fileInfo.absolutePath()
            + "/" + fileInfo.completeBaseName() + ".lrc";

    // 打开LRC文件
    QFile file(lyricPath);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text))
    {
        qDebug() << "Failed to open lyric file:" << lyricPath;
        return;
    }

    // 读取歌词文件
    QTextStream in(&file);

    // 读取UTF-8编码的歌词文件
    QByteArray data = file.readAll();

    // 转换为QString
    QString content = QString::fromUtf8(data);

    // 去除UTF-8 BOM
    if (!content.isEmpty() && content.at(0) == QChar(0xFEFF))
    {
        content.remove(0, 1);
    }

    // 按行读取歌词
    QStringList lines = content.split('\n');

    // 提取歌曲名称和歌手信息
    QString songName;
    QString singer;

    QRegularExpression infoRe(
        R"(\[\d{2}:\d{2}\.\d{2,3}\](.*?)\s+-\s+(.*))"
    );

    for (const QString &line : lines)
    {
        QRegularExpressionMatch match = infoRe.match(line.trimmed());

        if (match.hasMatch())
        {
            songName = match.captured(1).trimmed();
            singer = match.captured(2).trimmed();

            // 去除歌手英文括号中的别名
            int bracketIndex = singer.indexOf(" (");
            if (bracketIndex != -1)
            {
                singer = singer.left(bracketIndex);
            }

            break;
        }
    }

    // 更新歌曲名称和歌手名称
    ui->songNameLabel->setText(songName);
    ui->singerLabel->setText(singer);

    qDebug() << "Song name:" << songName;
    qDebug() << "Singer:" << singer;

    for (const QString &lineText : lines)
    {
        QString line = lineText.trimmed();

        qDebug() << "Lyric line:" << line;

        // 匹配歌词时间标签，例如 [01:23.45]
        QRegularExpression re(
                    "\\[(\\d+):(\\d+)(?:\\.(\\d+))?\\](.*)");

        QRegularExpressionMatch match = re.match(line);

        if (match.hasMatch())
        {
            int minutes = match.captured(1).toInt();
            int seconds = match.captured(2).toInt();

            // 将时间统一转换为毫秒
            QString fraction = match.captured(3);
            int milliseconds = 0;

            if (!fraction.isEmpty())
            {
                milliseconds = fraction.toInt();

                if (fraction.length() == 2)
                {
                    milliseconds *= 10;
                }
                else if (fraction.length() == 1)
                {
                    milliseconds *= 100;
                }
            }

            int time = minutes * 60000
                    + seconds * 1000
                    + milliseconds;

            LyricItem item;
            item.time = time;
            item.text = match.captured(4).trimmed();

            lyricList.push_back(item);
        }
    }

    file.close();

    // 按歌词时间排序
    std::sort(lyricList.begin(), lyricList.end(),
              [](const LyricItem &a, const LyricItem &b) {
        return a.time < b.time;
    });

    qDebug() << "Lyrics loaded:" << lyricList.size();
}

// 根据当前播放时间更新歌词
void MainWindow::updateLyrics(int currentTime)
{
    // 查找当前应该显示的歌词
    int index = -1;

    for (int i = 0; i < static_cast<int>(lyricList.size()); i++)
    {
        if (lyricList[i].time <= currentTime)
        {
            index = i;
        }
        else
        {
            break;
        }
    }

    // 清空三个歌词标签
    ui->previousLyricLabel->clear();
    ui->currentLyricLabel->clear();
    ui->nextLyricLabel->clear();

    // 当前时间还没有到第一句歌词
    if (index == -1)
    {
        return;
    }

    // 显示上一句歌词
    if (index > 0)
    {
        ui->previousLyricLabel->setText(lyricList[index - 1].text);
    }

    // 显示当前歌词
    ui->currentLyricLabel->setText(lyricList[index].text);

    // 显示下一句歌词
    if (index + 1 < static_cast<int>(lyricList.size()))
    {
        ui->nextLyricLabel->setText(lyricList[index + 1].text);
    }
}

// 接收用户选择的歌曲
void MainWindow::onSongSelected(const QString &songPath)
{
    currentSongPath = songPath;

    const bool firstStart = !player->isRunning();
    if (firstStart) {
        const QString relativePath = "./song/" + QFileInfo(songPath).fileName();
        if (!player->start(relativePath)) {
            qDebug() << "Failed to start MPlayer";
            return;
        }
        connect(player->getReadThread(), &MPlayerReadThread::outputReceived,
                this, &MainWindow::onMPlayerOutput);
    }

    // 更新当前歌曲在列表中的索引
    currentSongIndex = songList.indexOf(songPath);

    isAutoNextTriggered = false;

    // 重置当前播放时间
    ui->currentTimeLabel->setText("00:00");

    // 重置歌曲总时长
    ui->totalTimeLabel->setText("00:00");

    // 重置进度条
    ui->progressSlider->setValue(0);

    // 重置总时长变量
    totalTime = 0;

    // 加载当前歌曲对应的歌词
    loadLyrics(songPath);

    if (!firstStart) {
        player->sendCommand("loadfile \"" + songPath + "\"");
    }
    // 重新应用当前音量
    QString volumeCommand = QString("volume %1 1").arg(currentVolume);
    player->sendCommand(volumeCommand);

    // 等待 MPlayer 加载歌曲后，查询歌曲总时长
    player->sendCommand("get_time_length");

    qDebug() << "Current song path:" << currentSongPath;
}

// 接收 MPlayer 输出信息
void MainWindow::onMPlayerOutput(const QString &output)
{
    qDebug() << "MPlayer output:" << output;
    // 匹配歌曲总时长
    QRegularExpression lengthRe(
                "ANS_LENGTH=([0-9]+\\.?[0-9]*)");

    QRegularExpressionMatch lengthMatch =
            lengthRe.match(output);

    if (lengthMatch.hasMatch()) {
        double length = lengthMatch.captured(1).toDouble();

        totalTime = qRound(length);

        // 设置进度条范围
        ui->progressSlider->setRange(0, totalTime);

        // 只有刚获取歌曲总时长时，才初始化进度
        if (!ui->progressSlider->isSliderDown()) {
            ui->progressSlider->setValue(0);
        }

        int minutes = totalTime / 60;
        int seconds = totalTime % 60;

        QString timeText = QString("%1:%2")
                .arg(minutes, 2, 10, QChar('0'))
                .arg(seconds, 2, 10, QChar('0'));

        ui->totalTimeLabel->setText(timeText);

        qDebug() << "Song duration:" << timeText;
    }

    // 匹配当前播放时间
    QRegularExpression positionRe(
                "ANS_TIME_POSITION=([0-9]+\\.?[0-9]*)");

    QRegularExpressionMatch positionMatch =
            positionRe.match(output);

    if (output.contains("ANS_volume="))
    {
        qDebug() << "MPlayer 当前音量：" << output;
    }

    if (positionMatch.hasMatch()) {
        double position =
                positionMatch.captured(1).toDouble();

        int currentSeconds = qRound(position);

        int minutes = currentSeconds / 60;
        int seconds = currentSeconds % 60;

        QString timeText = QString("%1:%2")
                .arg(minutes, 2, 10, QChar('0'))
                .arg(seconds, 2, 10, QChar('0'));

        // 更新当前播放时间
        ui->currentTimeLabel->setText(timeText);

        // 用户没有拖动进度条时，才自动更新进度
        if (!ui->progressSlider->isSliderDown()) {
            ui->progressSlider->setValue(currentSeconds);
        }

        qDebug() << "Current playback time:" << timeText;

        // 根据当前播放时间更新歌词
        updateLyrics(static_cast<int>(position * 1000));

        // 检测歌曲是否播放结束
        if (totalTime > 0 &&
                currentSeconds >= totalTime &&
                !isAutoNextTriggered)
        {
            isAutoNextTriggered = true;

            qDebug() << "Song finished, playing next song";

            on_nextBtn_clicked();
            return;
        }
    }
}

// 播放/暂停按钮
void MainWindow::on_playBtn_clicked()
{
    if (currentSongPath.isEmpty()) {
        qDebug() << "No song selected";
        return;
    }

    // 切换播放状态
    player->sendCommand("pause");

    isPaused = !isPaused;
}

// 处理进度条拖动完成
void MainWindow::on_progressSlider_sliderReleased()
{
    if (currentSongPath.isEmpty())
    {
        timer->start(1000);
        return;
    }

    // 获取进度条当前的位置
    int position = ui->progressSlider->value();

    // 不允许直接 seek 到歌曲结束位置
    if (totalTime > 1 && position >= totalTime)
    {
        position = totalTime - 1;
    }

    // 发送跳转命令
    QString command = QString("seek %1 2").arg(position);
    player->sendCommand(command);

    qDebug() << "Seek to position:" << position;

    isPaused = false;

    // 重新启动进度查询定时器
    timer->start(1000);
}

// 音量调节
void MainWindow::on_volumeSlider_valueChanged(int value)
{
    // 保存当前音量
    currentVolume = value;

    if (player && !currentSongPath.isEmpty())
    {
        // 设置MPlayer音量，不改变播放状态
        QString command = QString("volume %1 1").arg(value);
        player->sendCommand(command);
    }

    if (isPaused)
    {
        isPaused = false;
        timer->start(1000);
    }

    qDebug() << "Volume changed:" << value;
}



void MainWindow::on_backBtn_clicked()
{
    // 检查歌曲列表是否为空
    if (songList.isEmpty())
    {
        return;
    }
    int index = currentSongIndex;

    // 计算上一首歌曲的索引
    index--;

    // 如果已经是第一首，则跳转到最后一首
    if (index < 0)
    {
        index = songList.size() - 1;
    }
    onSongSelected(songList.at(index));


}


void MainWindow::on_nextBtn_clicked()
{
    // 检查歌曲列表是否为空
    if (songList.isEmpty())
    {
        return;
    }
    int index = currentSongIndex;

    // 计算下一首歌曲的索引
    index++;

    // 如果已经是最后一首，则跳转到第一首
    if (index >= songList.size())
    {
        index = 0;
    }
    onSongSelected(songList.at(index));


}

