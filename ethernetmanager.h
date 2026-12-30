#ifndef ETHERNETMANAGER_H
#define ETHERNETMANAGER_H

#include <QObject>
#include <QTcpSocket>
#include <QUdpSocket>
#include <QTimer>
#include <QByteArray>
#include <QString>


class EthernetManager : public QObject
{
    Q_OBJECT
public:
    explicit EthernetManager(QObject *parent = nullptr);
    ~EthernetManager() override;

    void connectTcp();
    void disconnectTcp();
    qint64 sendTcp(const QByteArray &data);
    qint64 sendUdp(const QByteArray &data);
    bool isTcpConnected() const;

signals:
    void tcpConnected();
    void tcpDisconnected();
    void tcpError(const QString &errorMessage);
    void tcpDataReceived(const QByteArray &data);
    void udpDataReceived(const QByteArray &data);
    void udpError(const QString &errorMessage);

private:
    static constexpr char KRaspberryPiIp[] = "192.168.137.2";
    static constexpr quint16 KTcpPort = 5000;
    static constexpr quint16 KUdpLocalPort = 5001;
    static constexpr quint16 KUdpRemotePort = 5001;
    static constexpr int KReconnectIntervalMs = 2000;

    QTcpSocket tcpSocket_;
    QUdpSocket udpSocket_;
    QTimer reconnectTimer_;

    bool tcpConnectionRequested_ = false;

    void onTcpConnected();
    void onTcpDisconnected();
    void onTcpError();
    void attemptTcpConnection();
    void onTcpReadyRead();
    void onUdpReadyRead();
    void onUdpError();
};

#endif // ETHERNETMANAGER_H
