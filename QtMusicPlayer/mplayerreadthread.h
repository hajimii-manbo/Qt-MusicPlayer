#ifndef MPLAYERREADTHREAD_H
#define MPLAYERREADTHREAD_H

#include <QThread>
#include <QString>

class MPlayerReadThread : public QThread
{
    Q_OBJECT

public:
    explicit MPlayerReadThread(int readFd, QObject *parent = nullptr);
    // 停止读取线程
    void stopThread();

protected:
    void run() override;

signals:
    void outputReceived(const QString &output);

private:
    int readFd;
};

#endif // MPLAYERREADTHREAD_H
