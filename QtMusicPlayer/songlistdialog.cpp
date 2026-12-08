#include "songlistdialog.h"
#include "ui_songlistdialog.h"

#include <QDir>
#include <QFileInfo>
#include <QDebug>
#include <QListWidgetItem>
#include <QFile>
#include <QRegularExpression>

SongListDialog::SongListDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::SongListDialog)
{
    ui->setupUi(this);

    // 扫描歌曲
    scanSongs();

    // 关闭按钮
    connect(ui->closeBtn, &QPushButton::clicked,
            this, &SongListDialog::close);

    connect(ui->songListWidget, &QListWidget::itemClicked,
            this, &SongListDialog::onSongItemClicked);
}

SongListDialog::~SongListDialog()
{
    delete ui;
}


// 扫描歌曲目录
void SongListDialog::scanSongs()
{
    // 获取 song 文件夹
    QDir dir("./song");

    // 检查文件夹是否存在
    if (!dir.exists()) {
        qDebug() << "Song directory does not exist";
        return;
    }

    // 获取所有 mp3 文件
    QStringList filters;
    filters << "*.mp3" << "*.MP3";

    QFileInfoList files = dir.entryInfoList(
        filters,
        QDir::Files | QDir::NoDotAndDotDot,
        QDir::Name
    );

    // 遍历歌曲文件
    for (int i = 0; i < files.size(); i++) {

        QString filePath = files[i].absoluteFilePath();

        // 保存歌曲完整路径，供后续播放使用
        songList.append(filePath);

        // 获取同名 LRC 文件路径
        QString lyricPath = files[i].absolutePath()
                + "/" + files[i].completeBaseName() + ".lrc";

        QString displayName;

        // 打开 LRC 文件
        QFile lyricFile(lyricPath);

        if (lyricFile.open(QIODevice::ReadOnly | QIODevice::Text)) {

            // 读取 UTF-8 歌词内容
            QString content = QString::fromUtf8(lyricFile.readAll());

            // 去除 UTF-8 BOM
            if (!content.isEmpty() && content.at(0) == QChar(0xFEFF)) {
                content.remove(0, 1);
            }

            // 按行读取
            QStringList lines = content.split('\n');

            // 匹配 LRC 第一行的歌曲名称
            QRegularExpression infoRe(
                R"(\[\d{2}:\d{2}\.\d{2,3}\](.*?)\s+-\s+(.*))"
            );

            for (const QString &line : lines) {

                QRegularExpressionMatch match =
                        infoRe.match(line.trimmed());

                if (match.hasMatch()) {
                    displayName = match.captured(1).trimmed();
                    break;
                }
            }

            lyricFile.close();
        }

        // 如果没有提取到歌曲名称，使用原文件名
        if (displayName.isEmpty()) {
            displayName = files[i].completeBaseName();
        }

        // 在歌曲列表中显示歌曲名称
        ui->songListWidget->addItem(displayName);

        qDebug() << "Song name:" << displayName;
    }

    qDebug() << "Song scanning completed, total:"
             << songList.size();
}


// 获取歌曲列表
QStringList SongListDialog::getSongList() const
{
    return songList;
}

void SongListDialog::onSongItemClicked(QListWidgetItem *item)
{
    int index = ui->songListWidget->row(item);

    if (index < 0 || index >= songList.size()) {
        return;
    }

    // 获取当前选择歌曲的完整路径
    QString songPath = songList[index];

    qDebug() << "用户选择歌曲：" << songPath;

    // 将歌曲路径发送给主窗口
    emit songSelected(songPath);

    // 关闭歌曲列表窗口
    close();
}
