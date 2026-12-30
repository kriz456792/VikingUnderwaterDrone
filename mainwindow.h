#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "ethernetmanager.h"
#include "controllermanager.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private:
    Ui::MainWindow *ui;
    EthernetManager ethernetManager_;
    ControllerManager controllerManager_;

private slots:
    void onControllerStateUpdate(const ControllerState &state);
};
#endif // MAINWINDOW_H
