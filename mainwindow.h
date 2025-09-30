#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QTimer>
#include <QThread>
#include <QMainWindow>

#include "Connections/TcpClient.h"
#include "Connections/UdpConnection.h"
#include "QCustomplot/qcustomplot.h"

namespace Ui {
class MainWindow;
}

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

public slots:
    void onUpdateData(const QByteArray& ba);
    void updatePlot();

private:
    Ui::MainWindow *ui;

//  TcpClient* _connection;
    UdpConnection* connection_;
    QThread* networkThread_;

    QMutex dataMutex_;
    QTimer *plotTimer_;
    QVector<double> x_, y_;
    QCustomPlot *customPlot_;
};

#endif // MAINWINDOW_H
