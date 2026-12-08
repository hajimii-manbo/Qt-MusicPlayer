#ifndef MPLAYER_H
#define MPLAYER_H

#include <sys/types.h>
#include <QString>
#include "mplayerreadthread.h"

class MPlayer
{
public:
    MPlayer();
    ~MPlayer();

    // 启动 MPlayer
    bool start(const QString &songPath);

    // 关闭 MPlayer
    void stop();

    // 向 MPlayer 发送命令
    void sendCommand(const QString &command);

    // 读取 MPlayer 输出
    void readOutput();
    bool isRunning() const;

    // 获取 MPlayer 输出读取线程
    MPlayerReadThread *getReadThread();


private:
    pid_t pid;  // 保存 MPlayer 子进程的进程号
    int fifoFd;
    QString fifoPath;
    bool createFifo();

    int pipeFd[2];  // 无名管道的读写文件描述符

    MPlayerReadThread *readThread;
};

#endif // MPLAYER_H
