#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    connect(&ethernetManager_, &EthernetManager::tcpConnected,
            this, [this] (){
        qDebug() << "TCP Connected";

        QByteArray data = "TCP Hello from Windows!";
        qint64 bytesWritten = ethernetManager_.sendTcp(data);

        qDebug() << "Bytes Accepted:" << bytesWritten;

        QByteArray udpData = "UDP Hello from Windows!";
        qint64 udpBytesWritten = ethernetManager_.sendUdp(udpData);

        qDebug() << "UDP Bytes Accepted" << udpBytesWritten;
    });
    connect(&ethernetManager_, &EthernetManager::tcpDisconnected,
            this, [] (){
        qDebug() << "TCP Disconnected";
    });
    connect(&ethernetManager_, &EthernetManager::tcpError,
            this, [](const QString & errorMessage){
        qDebug() << errorMessage;
    });
    connect(&ethernetManager_, &EthernetManager::tcpDataReceived,
            this, [](const QByteArray &data){
        qDebug() << "TCP Bytes Received:" << data.size();
        qDebug() << "TCP Data Received:" << data;
    });
    connect(&ethernetManager_, &EthernetManager::udpDataReceived, this, [](const QByteArray &data){
        qDebug() << "UDP Bytes Received:" << data.size();
        qDebug() << "UDP Data Received:" << data;
    });
    connect(&ethernetManager_, &EthernetManager::udpError,
            this, [](const QString &errorMessage){
        qDebug() << "UDP Error:" << errorMessage;
    });

    connect(&controllerManager_, &ControllerManager::controllerStateUpdate, this, &MainWindow::onControllerStateUpdate);

    ethernetManager_.connectTcp();

    //Timer used for testing disconnect
    // QTimer::singleShot(5000, this, [this](){
    //     qDebug() << "Disconnecting intentionally";
    //     ethernetManager_.disconnectTcp();
    // });
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onControllerStateUpdate(const ControllerState &state)
{
    qDebug() << state.connected << state.leftX << state.leftY;
}
