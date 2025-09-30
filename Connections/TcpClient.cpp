#include "TcpClient.h"

#include <QDebug>

#include "Structs/OscilloscopeStruct.h"

TcpClient::TcpClient(const QHostAddress &address, const quint16 port, QObject *parent) :
    QObject (parent),
    port_(port),
    address_(address),
    socket_(new QTcpSocket(this))
{
    connect(socket_.data(), &QTcpSocket::readyRead, this, &TcpClient::readData);
}

TcpClient::~TcpClient()
{
    if(socket_){
        close();
    }
}

void TcpClient::connectToServer()
{
    if(socket_ && (socket_->state() == QAbstractSocket::ConnectedState)){
        return;
    }

    socket_->connectToHost(address_, port_);
    socket_->waitForConnected();
}

void TcpClient::close()
{
    if(socket_->state() != QAbstractSocket::UnconnectedState){
        socket_->disconnectFromHost();
        if(socket_->state() == QAbstractSocket::ClosingState){
            socket_->waitForDisconnected(500);
        }
    }
}

void TcpClient::write(const QByteArray &data)
{
    socket_->write(data, data.size());
    socket_->flush();
    socket_->waitForBytesWritten();
}

void TcpClient::readData()
{
    if(!socket_->waitForReadyRead()){
        return;
    }

    QByteArray array;
    if(socket_->read(array.data(), sizeof(OscilloscopeInfo)) != sizeof(OscilloscopeInfo)){
        return;
    }

    emit recievedData(array);
}
