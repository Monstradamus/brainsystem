

#include "digitalclock.h"

//! [0]
DigitalClock::DigitalClock(QWidget *parent)
    : QLCDNumber(parent)
{
    setSegmentStyle(Filled);
    time = new QTime;
    timer = new QTimer(this);
    connect(timer, SIGNAL(timeout()), this, SLOT(showTime()));

    time->setHMS(0, 0, 0, 0);
    sec=0;
    min=0;
    showTime();
    flag_sec=1;

}
//! [0]

//! [1]
void DigitalClock::showTime()
//! [1] //! [2]
{
    //QTime time = QTime::currentTime();
    time->setHMS(0, min, sec++, 0);
    QString text = time->toString("mm:ss");
    if (sec == 61) { sec = 0; min++; }
    //if ((time->second() % 2) == 0)
    //    text[2] = ' ';
    display(text);
    if (flag_sec)
    {
        if((sec==20)&(!min)) emit sec20Time();
        if((sec==50)&(!min)) emit sec10Time();
        if((sec==60)&(!min)) emit sec60Time();
        if((sec>55)&(sec<60)&(!min)) emit lastTime();
    }
    else
    {
        if((sec>16)&(sec<20)&(!min)) emit lastTime();
        if((sec==20)&(!min)) emit sec60Time();
        if((sec==10)&(!min)) emit sec20Time();
        if((sec>20)&(!min)) sec=61;
    }
}
//! [2]
void DigitalClock::start()
{   timer->start(1000);
    time->setHMS(0, 0, 0, 0);

    sec=0;
    emit startTime();

}

void DigitalClock::clear()
{
    time->setHMS(0, 0, 0, 0);
    QString text = time->toString("mm:ss");
    if ((time->second() % 2) == 0)
        text[2] = ' ';
    display(text);
    timer->stop();
    sec=0;
    min=0;
}
void DigitalClock::stop()
{
    timer->stop();

}

void DigitalClock::setMode(int flag)
{
    flag_sec=flag;
}
