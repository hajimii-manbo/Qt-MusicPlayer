#ifndef SONGLISTDIALOG_H
#define SONGLISTDIALOG_H

#include <QDialog>
#include <QStringList>
#include <QListWidgetItem>

namespace Ui {
class SongListDialog;
}

class SongListDialog : public QDialog
{
    Q_OBJECT

public:
    explicit SongListDialog(QWidget *parent = nullptr);
    ~SongListDialog();

    // 获取歌曲列表
    QStringList getSongList() const;

signals:
    // 用户选择歌曲时发送歌曲完整路径
    void songSelected(const QString &songPath);


private:
    Ui::SongListDialog *ui;

    QStringList songList;

    void scanSongs();

private slots:
    void onSongItemClicked(QListWidgetItem *item);
};

#endif // SONGLISTDIALOG_H
