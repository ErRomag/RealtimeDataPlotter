#ifndef UDPCONNECTION_H
#define UDPCONNECTION_H

#include <QUdpSocket>
#include <QHostAddress>
#include <QSharedPointer>

class UdpConnection : public QObject
{
    Q_OBJECT
public:
    UdpConnection(const QHostAddress &address = QHostAddress::Any, const quint16 port = 0,
                  QObject *parent = nullptr);

    ~UdpConnection();

    void bind();
    void close();

    void write(const QByteArray& data);

public slots:
    void readPendingDatagrams();

signals:
    void recievedData(const QByteArray& msg);

private:
    quint16 port_;
    QHostAddress address_;
    QSharedPointer<QUdpSocket> socket_;
};

#endif // UDPCONNECTION_H
