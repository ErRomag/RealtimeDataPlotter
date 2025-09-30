#ifndef TCPCLIENT_H
#define TCPCLIENT_H

#include <QTcpSocket>
#include <QHostAddress>
#include <QSharedPointer>

class TcpClient : public QObject
{
    Q_OBJECT
public:
    explicit TcpClient(const QHostAddress &address = QHostAddress::Any, const quint16 port = 0,
                       QObject *parent = nullptr);
    ~TcpClient();

    void connectToServer();
    void close();

    void write(const QByteArray& data);

public slots:
    void readData();

signals:
    void recievedData(const QByteArray& msg);

private:
    quint16 port_;
    QHostAddress address_;
    QSharedPointer<QTcpSocket> socket_;
};

#endif // TCPCLIENT_H
