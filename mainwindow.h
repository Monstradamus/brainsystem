#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>
#include "settingsdialog.h"
#include <QtSerialPort/QSerialPort>

#include <QtWidgets/QApplication>
#include <QtWidgets/QMainWindow>
#include "digitalclock.h"

#include <QtMultimedia/QMediaPlayer>
#include <QtMultimedia/QAudioOutput>

#include <QFont>
#include <QStringList>
#include <QTimer>
#include <QSet>


namespace Ui {
class MainWindow;
}

class NumberedButton;

class MainWindow : public QMainWindow
{
    Q_OBJECT


public:
    explicit MainWindow(QWidget *parent = 0);
    ~MainWindow();

private:
    Ui::MainWindow *ui;
    SettingsDialog *settings;
    QSerialPort *serial;
    QLabel *status;
    QList<NumberedButton*> textLabel;
    QSet<int> editedTableCells;
    int numBut=4;
    void clearNumBut();
    DigitalClock DC_main;
    //DigitalClock DC_submain;
    int sec2;
    QTimer *timer2;
    int flag_sec2;
    QString Viewtimer;


    int count=0;

    QMediaPlayer *player_signal;
    QStringList signalFiles;

    void showStatusMessage(const QString &message);
    void playSignal(int index);



private slots:
    void openSerialPort();
    void closeSerialPort();
    void handleError(QSerialPort::SerialPortError error);
    void writeData(const QByteArray &data);
    void readData();

    void worktimer2();




    void startTime();
    void sec20Time();
    void sec10Time();
    void sec60Time();
    void lastTime();

    void on_b_start_clicked();
    void on_b_reset_clicked();
    void on_actionInfo_triggered();
    void on_pushButton_clicked();
    void on_b_continue_clicked();
};

#endif // MAINWINDOW_H
