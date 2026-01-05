#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QProcess>
#include <QApplication>
#include <QMessageBox>
#include <QTcpSocket>
#include <QTimer>
#include <QDebug>
#include <QTextStream>
#include <QSocketNotifier>
#include <unistd.h>
#include <QTime>
#include <QEventLoop>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    void delay(int milliseconds);
    ~MainWindow();

private slots:
    void on_btn_prev_pressed();

    void on_btn_next_pressed();

    void on_btn_restart_pressed();

    void on_slider_speed_valueChanged(int value);

    void on_btn_connect_pressed();

    void on_socket_connected();

    void on_socket_readyread();

    void on_socket_state_changed(QAbstractSocket::SocketState socketState);

    void on_socket_disconnected();

    void on_socket_error(QAbstractSocket::SocketError socketError);


    void on_btn_pump_toggle_toggled(bool checked);

    void on_txt_command_returnPressed();

private:
    Ui::MainWindow *ui;
    QTcpSocket *sockt;
    QSocketNotifier *stdinNotifier;
    int threshold = 30;
    bool m_state=false;
};
#endif // MAINWINDOW_H
