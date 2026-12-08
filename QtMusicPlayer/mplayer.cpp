#include "mplayer.h"
#include "mplayerreadthread.h"

#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <QDebug>
#include <errno.h>
#include <QByteArray>

MPlayer::MPlayer()
{
    pid = -1;
    fifoFd = -1;
    fifoPath = "./fifo_cmd";

    pipeFd[0] = -1;
    pipeFd[1] = -1;

    readThread = nullptr;
}
MPlayer::~MPlayer()
{
    stop();
}


// 启动 MPlayer
bool MPlayer::start(const QString &songPath)
{
    if (pid > 0) {
        qDebug() << "MPlayer is already running";
        return true;
    }

    // 创建 FIFO 命名管道
    if (!createFifo()) {
        return false;
    }

    // 创建无名管道
    if (pipe(pipeFd) == -1) {
        qDebug() << "Failed to create anonymous pipe";
        unlink(fifoPath.toLocal8Bit().constData());
        return false;
    }

    // 创建子进程
    pid = fork();

    if (pid < 0) {
        qDebug() << "Failed to create MPlayer process";

        close(pipeFd[0]);
        close(pipeFd[1]);
        pipeFd[0] = -1;
        pipeFd[1] = -1;

        unlink(fifoPath.toLocal8Bit().constData());
        return false;
    }

    if (pid == 0) {
        // 子进程：关闭不需要的读端
        close(pipeFd[0]);

        // 将标准输出和标准错误都重定向到无名管道
        dup2(pipeFd[1], STDOUT_FILENO);
        dup2(pipeFd[1], STDERR_FILENO);

        // 关闭原来的写端
        close(pipeFd[1]);

        // 启动 MPlayer
        execlp("mplayer",
               "mplayer",
               "-ac",
               "mad",
               "-slave",
               "-quiet",
               "-idle",
               "-input",
               "file=./fifo_cmd",
               songPath.toLocal8Bit().constData(),
               (char *)NULL);

        // 如果执行到这里，说明 execlp 失败
        _exit(127);
    }

    // 父进程：关闭不需要的写端
    close(pipeFd[1]);
    pipeFd[1] = -1;

    // 打开 FIFO 写入端
    fifoFd = open(fifoPath.toLocal8Bit().constData(), O_WRONLY);

    if (fifoFd == -1) {
        qDebug() << "Failed to open FIFO";
        stop();
        return false;
    }

    // 创建读取线程
    readThread = new MPlayerReadThread(pipeFd[0]);

    // 启动读取线程
    readThread->start();

    qDebug() << "MPlayer started successfully, PID:" << pid;
    qDebug() << "FIFO opened successfully";
    qDebug() << "Anonymous pipe created successfully";

    return true;
}


// 关闭 MPlayer
void MPlayer::stop()
{
    // 1. 通知读取线程停止
    if (readThread != nullptr) {
        readThread->stopThread();

        // 等待读取线程退出
        readThread->wait();

        delete readThread;
        readThread = nullptr;
    }

    // 2. 关闭无名管道读取端
    if (pipeFd[0] != -1) {
        close(pipeFd[0]);
        pipeFd[0] = -1;
    }

    // 3. 关闭无名管道写入端
    if (pipeFd[1] != -1) {
        close(pipeFd[1]);
        pipeFd[1] = -1;
    }

    // 4. 关闭 FIFO 文件描述符
    if (fifoFd != -1) {
        close(fifoFd);
        fifoFd = -1;
    }

    // 5. 结束 MPlayer 子进程
    if (pid > 0) {
        kill(pid, SIGTERM);
        waitpid(pid, nullptr, 0);

        qDebug() << "MPlayer stopped";

        pid = -1;
    }

    // 6. 删除 FIFO 文件
    if (!fifoPath.isEmpty()) {
        unlink(fifoPath.toLocal8Bit().constData());
        qDebug() << "FIFO removed";
    }
}


bool MPlayer::createFifo()
{
    // 创建命名管道
    if (mkfifo(fifoPath.toLocal8Bit().constData(), 0666) == -1)
    {
        if (errno != EEXIST)
        {
            qDebug() << "Failed to create FIFO";
            return false;
        }
    }

    qDebug() << "FIFO created successfully";
    return true;
}

// 向 MPlayer 发送命令
void MPlayer::sendCommand(const QString &command)
{
    if (fifoFd == -1) {
        qDebug() << "FIFO is not open";
        return;
    }

    // 将命令转换为字节数组
    QByteArray data = command.toLocal8Bit();

    // MPlayer 命令需要以换行符结尾
    data.append('\n');

    // 将命令写入 FIFO
    ssize_t ret = write(fifoFd, data.constData(), data.size());

    if (ret == -1) {
        qDebug() << "Failed to send MPlayer command";
    } else if (ret != data.size()) {
        qDebug() << "Incomplete MPlayer command write";
    } else {
        qDebug() << "MPlayer command sent:" << command
                 << "PID:" << pid
                 << "FIFO:" << fifoFd;
    }
}

// 读取 MPlayer 输出
void MPlayer::readOutput()
{
    if (pipeFd[0] == -1) {
        qDebug() << "Anonymous pipe is not open";
        return;
    }

    char buffer[1024] = {0};

    ssize_t bytesRead = read(pipeFd[0], buffer, sizeof(buffer) - 1);

    if (bytesRead > 0) {
        buffer[bytesRead] = '\0';
        qDebug() << "MPlayer output:" << buffer;
    }
    else if (bytesRead == 0) {
        qDebug() << "MPlayer output pipe closed";
    }
    else {
        qDebug() << "Failed to read MPlayer output";
    }
}

// 获取 MPlayer 输出读取线程
MPlayerReadThread *MPlayer::getReadThread()
{
    return readThread;
}

bool MPlayer::isRunning() const
{
    return pid > 0;
}
