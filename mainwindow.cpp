#include "mainwindow.h"
#include "ui_mainwindow.h"


#include <QMessageBox>
#include <QLabel>
#include <QtSerialPort/QSerialPort>
#include <QPainter>
#include <QGridLayout>
#include <QList>
#include <QPaintEvent>
#include <QDir>
#include <QUrl>

#define CMD_START "#0*"
#define CMD_STOP "#A*"

class NumberedButton : public QWidget
{
public:
    explicit NumberedButton(const QPixmap &image, QWidget *parent = 0)
        : QWidget(parent), m_image(image)
    {
        setMinimumSize(m_image.size());
    }

    void setNumber(const QString &number)
    {
        m_number = number;
        update();
    }

    QSize sizeHint() const override
    {
        return m_image.size();
    }

protected:
    void paintEvent(QPaintEvent *event) override
    {
        Q_UNUSED(event);

        QPainter painter(this);
        const int x = (width() - m_image.width()) / 2;
        const int y = (height() - m_image.height()) / 2;
        painter.drawPixmap(x, y, m_image);

        if (!m_number.isEmpty()) {
            painter.setPen(Qt::black);
            painter.setFont(QFont("Arial", 35));
            painter.drawText(QRect(x, y, m_image.width(), m_image.height()),
                             Qt::AlignCenter, m_number);
        }
    }

private:
    QPixmap m_image;
    QString m_number;
};



MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    status = new QLabel;
    ui->statusBar->addWidget(status);



    //! [1]
        serial = new QSerialPort(this);
    //! [1]
        settings = new SettingsDialog;
        connect(ui->ac_portSettings, &QAction::triggered, settings, &MainWindow::show);
        connect(ui->ac_portConnect, &QAction::triggered, this, &MainWindow::openSerialPort);
        connect(ui->ac_portDisconnect, &QAction::triggered, this, &MainWindow::closeSerialPort);
        connect(serial, &QSerialPort::errorOccurred,
                this, &MainWindow::handleError);
    //! [2]
        connect(serial, &QSerialPort::readyRead, this, &MainWindow::readData);

        ui->verticalLayout_5->addWidget(&DC_main);
        DC_main.setMinimumSize(200, 100);
        //ui->verticalLayout_2->addWidget(&DC_submain);
        //DC_submain.setMinimumSize(200, 100);
        //ui->verticalLayout_2->addStretch();


        auto *audioOutput = new QAudioOutput(this);
        player_signal = new QMediaPlayer(this);
        player_signal->setAudioOutput(audioOutput);
        const QString signalsDir = QDir(qApp->applicationDirPath()).filePath("signals");
        signalFiles = {
            QDir(signalsDir).filePath("falstart.mp3"),
            QDir(signalsDir).filePath("start.mp3"),
            QDir(signalsDir).filePath("20sec.mp3"),
            QDir(signalsDir).filePath("10sec.mp3"),
            QDir(signalsDir).filePath("stop.mp3"),
            QDir(signalsDir).filePath("answer.mp3")
        };

       const QString buttonImages[] = {
           QStringLiteral(":/images/ButtonCrysTR.png"),
           QStringLiteral(":/images/ButtonCrysY.png"),
           QStringLiteral(":/images/ButtonCrysDMG.png"),
           QStringLiteral(":/images/ButtonCrysDB.png")
       };

       const auto addButton = [this](QGridLayout *grid, const QString &imagePath, int row) {
           NumberedButton *button = new NumberedButton(QPixmap(imagePath));
           textLabel.append(button);
           grid->addWidget(button, row, 0);
       };

       for (int i = 0; i < numBut; ++i) {
           addButton(ui->gL_leftBalls, buttonImages[i], i);
       }
       for (int i = 0; i < numBut; ++i) {
           addButton(ui->gL_rightBalls, buttonImages[i], i);
       }
        connect(&DC_main, SIGNAL(startTime()), this, SLOT(startTime()));
        connect(&DC_main, SIGNAL(sec20Time()), this, SLOT(sec20Time()));
        connect(&DC_main, SIGNAL(sec10Time()), this, SLOT(sec10Time()));
        connect(&DC_main, SIGNAL(sec60Time()), this, SLOT(sec60Time()));
        connect(&DC_main, SIGNAL(lastTime()), this, SLOT(lastTime()));

        timer2 = new QTimer(this);
        timer2->setInterval(1); // Задаем интервал таймера
        connect(timer2, SIGNAL(timeout()), this, SLOT(worktimer2()));
        sec2=0;
        worktimer2();
        flag_sec2=1;
        timer2->start();

        ui->listWidget->addItem("Нажмите кнопку сброса!");
        ui->listWidget->scrollToBottom();
}

MainWindow::~MainWindow()
{
    delete ui;
    delete settings;
}

void MainWindow::openSerialPort()
{
    SettingsDialog::Settings p = settings->settings();
    serial->setPortName(p.name);
    serial->setBaudRate(p.baudRate);
    serial->setDataBits(p.dataBits);
    serial->setParity(p.parity);
    serial->setStopBits(p.stopBits);
    serial->setFlowControl(p.flowControl);
    if (serial->open(QIODevice::ReadWrite)) {

        showStatusMessage(tr("Connected to %1 : %2, %3, %4, %5, %6")
                          .arg(p.name).arg(p.stringBaudRate).arg(p.stringDataBits)
                          .arg(p.stringParity).arg(p.stringStopBits).arg(p.stringFlowControl));
    } else {
        QMessageBox::critical(this, tr("Error"), serial->errorString());

        showStatusMessage(tr("Open error"));

    }

}
//! [4]

//! [5]
void MainWindow::closeSerialPort()
{
    if (serial->isOpen())
        serial->close();
   // console->setEnabled(false);
   // ui->actionConnect->setEnabled(true);
   // ui->actionDisconnect->setEnabled(false);
   // ui->actionConfigure->setEnabled(true);
    showStatusMessage(tr("Disconnected"));
}
//! [5]

//! [6]
void MainWindow::writeData(const QByteArray &data)
{
    serial->write(data);
}
//! [6]

//! [7]
void MainWindow::readData()
{
    int a;
    int b;
    QByteArray data = serial->readLine();
    DC_main.stop();
    playSignal(5);
    for(int i=0; i<data.size(); i++)
    {
        if ((data[i]>='0')&&(data[i]<='7') ){
            textLabel[data[i]-'0']->setNumber(QString::number(++count));
            if (data[i]-'0' < 4) a = 0;
            else a = 1;
            if (data[i]-'0' < 4) b = data[i]-'0';
            else b = data[i]-'0'-4;
        }
    }
     QString StringItem;
     QTableWidgetItem *pToItem;
     pToItem  = ui->tableWidget->item(b,a);
     StringItem=pToItem->text();
     StringItem = StringItem + "   " + Viewtimer + "мс";
     ui->listWidget->addItem(StringItem);
     ui->listWidget->scrollToBottom();
}

void MainWindow::handleError(QSerialPort::SerialPortError error)
{
    if (error == QSerialPort::ResourceError) {
        QMessageBox::critical(this, tr("Критическая ошибка"), serial->errorString());
        closeSerialPort();
    }
}

void MainWindow::showStatusMessage(const QString &message)
{
    status->setText(message);
}


void MainWindow::clearNumBut()
{
    for (int i=0; i<numBut*2; i++)
    textLabel[i]->setNumber(QString());
}



void MainWindow::playSignal(int index)
{
    if (index < 0 || index >= signalFiles.size())
        return;

    player_signal->stop();
    player_signal->setSource(QUrl::fromLocalFile(signalFiles.at(index)));
    player_signal->play();
}

void MainWindow::startTime()
{
    playSignal(1);

}

void MainWindow::sec20Time()
{
    playSignal(2);
}

void MainWindow::sec10Time()
{
    playSignal(3);
}

void MainWindow::sec60Time()
{
    playSignal(4);
}

void MainWindow::lastTime()
{
    playSignal(3);
}

void MainWindow::on_b_start_clicked()
{
    DC_main.start();
    QByteArray data;
    data.append(10);
    writeData(data);
    sec2=0;
    ui->listWidget->addItem("Время");
    ui->listWidget->scrollToBottom();
}

void MainWindow::on_b_reset_clicked()
{
    clearNumBut();
    DC_main.stop();
    QByteArray data;
    data.append(11);
    writeData(data);
    ui->listWidget->clear();
    count = 0;
    DC_main.clear();
    timer2->stop();
    timer2->start(1);
    sec2=0;
}

void MainWindow::on_actionInfo_triggered()
{
    QMessageBox::information(this,
                                 "Разработчики",
                                 " BS_MAESTRO\n Разработано MelexinVN, МНХС, КИИ РГРТУ\n Мелехин В.Н., Серебряков А.Е.",
                                 QMessageBox::Ok);
    //showStatusMessage(tr("BS_MAESTRO Разработано MelexinVN, МНХС, КИИ РГРТУ"));
}

void MainWindow::worktimer2()
{
    Viewtimer = QString::number(sec2++);
}

void MainWindow::on_pushButton_clicked()
{
    QString StringItem;

    QTableWidgetItem *pToItem;
    pToItem  = ui->tableWidget->item(7,1);
    StringItem=pToItem->text();
    StringItem = StringItem + "   " + Viewtimer + "мс";
    ui->listWidget->addItem(StringItem);
    ui->listWidget->scrollToBottom();
}

void MainWindow::on_b_continue_clicked()
{
    QByteArray data;
    data.append(12);
    writeData(data);
}
