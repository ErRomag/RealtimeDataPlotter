#include "mainwindow.h"
#include "ui_mainwindow.h"

#include <QThread>
#include "Structs/OscilloscopeStruct.h"

MainWindow::MainWindow(QWidget *parent) :
    QMainWindow(parent),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    networkThread_ = new QThread(this);

    // _connection = new TcpClient(QHostAddress("127.0.0.1"), 25000);
    connection_ = new UdpConnection(QHostAddress("127.0.0.1"), 24000);

    connection_->moveToThread(networkThread_);

    connect(ui->pushButtonConnect, &QPushButton::clicked, connection_, &UdpConnection::bind);
    connect(connection_, &UdpConnection::recievedData, this, &MainWindow::onUpdateData);

//    connect(ui->pushButtonConnect, &QPushButton::clicked, _connection, &TcpClient::connectToServer);
//    connect(_connection, &TcpClient::recievedData, this, &MainWindow::onUpdateData);

    connect(networkThread_, &QThread::finished, connection_, &TcpClient::deleteLater);
    connect(networkThread_, &QThread::finished, networkThread_, &QThread::deleteLater);
    networkThread_->start();

    customPlot_ = new QCustomPlot(this);
    customPlot_->axisRect()->setupFullAxesBox();
    customPlot_->setInteractions(QCP::iRangeDrag | QCP::iRangeZoom);
    customPlot_->setMinimumSize(this->width(), this->height());
    customPlot_->addGraph();
    customPlot_->xAxis->setLabel("t");
    customPlot_->yAxis->setLabel("V");
    customPlot_->xAxis->setRange(0, 1000);
    customPlot_->yAxis->setRange(0, 50);
    customPlot_->replot();
    ui->verticalLayout->insertWidget(0, customPlot_, Qt::AlignCenter);

    plotTimer_ = new QTimer(this);
    plotTimer_->setInterval(33);
    connect(plotTimer_, &QTimer::timeout, this, &MainWindow::updatePlot);
    plotTimer_->start();
}

MainWindow::~MainWindow()
{
    networkThread_->quit();
    networkThread_->wait(3000);

    delete ui;
}

void MainWindow::onUpdateData(const QByteArray& ba)
{
    QMutexLocker locker(&dataMutex_);

    OscilloscopeInfo os;
    memcpy(&os, ba.data(), sizeof(OscilloscopeInfo));

    x_.push_back(os.time);
    y_.push_back(os.voltage);

    if(x_.size() > 10000){
        x_.remove(0, 1000);
        y_.remove(0, 1000);
    }
}

void MainWindow::updatePlot()
{
    QMutexLocker locker(&dataMutex_);
    if(!x_.isEmpty()){
        customPlot_->graph(0)->addData(x_, y_);
        x_.clear();
        y_.clear();

        customPlot_->xAxis->rescale();
        customPlot_->xAxis->setRange(customPlot_->xAxis->range().upper, 100, Qt::AlignRight);
        customPlot_->replot();
    }
}
