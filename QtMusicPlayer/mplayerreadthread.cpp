#include "mplayerreadthread.h"

#include <unistd.h>
#include <poll.h>
#include <QDebug>

// 构造函数
MPlayerReadThread::MPlayerReadThread(int readFd, QObject *parent)
    : QThread(parent)
{
    this->readFd = readFd;
}

// 停止读取线程
void MPlayerReadThread::stopThread()
{
    requestInterruption();
}

// 线程执行函数
void MPlayerReadThread::run()
{
    char buffer[1024];

    struct pollfd pfd;
    pfd.fd = readFd;
    pfd.events = POLLIN;

    while (!isInterruptionRequested()) {
        // 最多等待 200 毫秒
        int ret = poll(&pfd, 1, 200);

        if (isInterruptionRequested()) {
            break;
        }

        if (ret > 0 && (pfd.revents & POLLIN)) {
            ssize_t bytesRead = read(readFd, buffer, sizeof(buffer) - 1);

            if (bytesRead > 0) {
                buffer[bytesRead] = '\0';

                QString output = QString::fromLocal8Bit(buffer);

                emit outputReceived(output);
            }
            else if (bytesRead == 0) {
                qDebug() << "MPlayer output pipe closed";
                break;
            }
            else {
                qDebug() << "Failed to read MPlayer output";
                break;
            }
        }
        else if (ret < 0) {
            qDebug() << "Failed to poll MPlayer output";
            break;
        }
    }
}
