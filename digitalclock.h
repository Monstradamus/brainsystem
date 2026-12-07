#ifndef DIGITALCLOCK_H
#define DIGITALCLOCK_H

#include <QLCDNumber>
#include <QtWidgets>

//! [0]
class DigitalClock : public QLCDNumber
{
    Q_OBJECT

public:
    DigitalClock(QWidget *parent = 0);
    void start();
    void clear();
    void stop();
    void setMode(int flag);
private:
    QTime *time;
    int sec;
    int min;
    QTimer *timer;
    int flag_sec;

private slots:
    void showTime();

signals:
    void startTime();
    void sec20Time();
    void sec10Time();
    void sec60Time();
    void lastTime();
};
//! [0]

#endif
