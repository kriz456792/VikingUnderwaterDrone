#include "ethernetmanager.h"

#include <QHostAddress>
#include <QDebug>
#include <QNetworkDatagram>
#include <QTime>

EthernetManager::EthernetManager(QObject *parent)
    : QObject{parent}
{
    //Signal connections.
    connect(&tcpSocket_, &QTcpSocket::connected, this, &EthernetManager::onTcpConnected);
    connect(&tcpSocket_, &QTcpSocket::disconnected, this, &EthernetManager::onTcpDisconnected);
    connect(&tcpSocket_, &QTcpSocket::errorOccurred, this, &EthernetManager::onTcpError);
    connect(&tcpSocket_, &QTcpSocket::readyRead, this, &EthernetManager::onTcpReadyRead);
    connect(&reconnectTimer_, &QTimer::timeout, this, &EthernetManager::attemptTcpConnection);
    connect(&udpSocket_, &QUdpSocket::readyRead, this, &EthernetManager::onUdpReadyRead);
    connect(&udpSocket_, &QUdpSocket::errorOccurred, this, &EthernetManager::onUdpError);

    reconnectTimer_.setInterval(KReconnectIntervalMs); //Timer interval or timer lifespan.
    reconnectTimer_.setSingleShot(true); //Timer expires once per start.

    //Binding udp connection to pi port 5001
    if (udpSocket_.bind(QHostAddress::AnyIPv4, KUdpLocalPort))
    {
        qDebug() << "UDP socket bound successfully";
    }
    else
    {
        qWarning() << "UDP bind failed" << udpSocket_.errorString();
    }
}

EthernetManager::~EthernetManager()
{
    QObject::disconnect(&tcpSocket_, nullptr, this, nullptr);
    QObject::disconnect(&udpSocket_, nullptr, this, nullptr);

    reconnectTimer_.stop();
}

void EthernetManager::onTcpConnected()
{
    qDebug() << QTime::currentTime() << "TCP Connection Stablished";
    reconnectTimer_.stop();

    emit tcpConnected();
}

void EthernetManager::onTcpDisconnected()
{
    if (tcpConnectionRequested_ && !reconnectTimer_.isActive())
    {
        reconnectTimer_.start();
    }

    qDebug() << QTime::currentTime() << "TCP connection lost";

    emit tcpDisconnected();
}

void EthernetManager::onTcpError()
{
    qDebug() << QTime::currentTime() << tcpSocket_.errorString();

    if (tcpConnectionRequested_ &&
        !isTcpConnected() &&
        !reconnectTimer_.isActive())
    {
        reconnectTimer_.start();
    }

    emit tcpError(tcpSocket_.errorString());
}

void EthernetManager::attemptTcpConnection()
{
    if (tcpConnectionRequested_ &&
        tcpSocket_.state() == QAbstractSocket::UnconnectedState)
    {
        qDebug() << QTime::currentTime() << "Attempting TCP Connection";

        tcpSocket_.connectToHost(KRaspberryPiIp, KTcpPort);
    }
}

void EthernetManager::connectTcp()
{
    tcpConnectionRequested_ = true;
    attemptTcpConnection();
}

void EthernetManager::disconnectTcp()
{
    tcpConnectionRequested_ = false;
    reconnectTimer_.stop();

    if(isTcpConnected())
    {
        tcpSocket_.disconnectFromHost();
    }
    else
    {
        tcpSocket_.abort();
    }
}

qint64 EthernetManager::sendTcp(const QByteArray &data)
{
    if (!isTcpConnected())
    {
        return -1;
    }

    return tcpSocket_.write(data);
}

qint64 EthernetManager::sendUdp(const QByteArray &data)
{
    return udpSocket_.writeDatagram(data, QHostAddress(KRaspberryPiIp), KUdpRemotePort);
}

bool EthernetManager::isTcpConnected() const
{
    return tcpSocket_.state() == QAbstractSocket::ConnectedState;
}

void EthernetManager::onTcpReadyRead()
{
    QByteArray data = tcpSocket_.readAll();

    emit tcpDataReceived(data);
}

void EthernetManager::onUdpReadyRead()
{
    while (udpSocket_.hasPendingDatagrams())
    {
        QNetworkDatagram datagram = udpSocket_.receiveDatagram();

        if (!datagram.isValid())
        {
            break;
        }
        emit udpDataReceived(datagram.data());
    }
}

void EthernetManager::onUdpError()
{
    emit udpError(udpSocket_.errorString());
}










