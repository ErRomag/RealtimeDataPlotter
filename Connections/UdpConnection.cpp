#include "UdpConnection.h"

#include <QNetworkDatagram>

UdpConnection::UdpConnection(const QHostAddress &address, const quint16 port,
                             QObject *parent) :
    QObject (parent),
    port_(port),
    address_(address),
    socket_(new QUdpSocket(this))
{
    connect(socket_.data(), &QUdpSocket::readyRead, this, &UdpConnection::readPendingDatagrams);
}

UdpConnection::~UdpConnection()
{
    if(!socket_.isNull()){
        close();
    }
}

void UdpConnection::bind()
{
    if(socket_->state() == QAbstractSocket::BoundState){
        return;
    }
    socket_->bind(address_, port_);
}

void UdpConnection::close()
{
    if(socket_->state() != QAbstractSocket::UnconnectedState){
        socket_->disconnectFromHost();
        if(socket_->state() == QAbstractSocket::ClosingState){
            socket_->waitForDisconnected(500);
        }
    }
}

void UdpConnection::write(const QByteArray &data)
{
    socket_->writeDatagram(data);
}

void UdpConnection::readPendingDatagrams()
{
    while (socket_->hasPendingDatagrams())
    {
        QByteArray datagram;
        datagram.resize(socket_->pendingDatagramSize());
        socket_->readDatagram(datagram.data(), datagram.size());
        emit recievedData(datagram);
    }
}
