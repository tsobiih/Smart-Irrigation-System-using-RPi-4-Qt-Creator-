#include "mainwindow.h"
#include "./ui_mainwindow.h"

#define PAGE_0  0
#define PAGE_1  1
#define PAGE_2  2

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentIndex(PAGE_0);

    sockt = new QTcpSocket(this);

    connect(sockt,&QTcpSocket::connected,this,&MainWindow::on_socket_connected);
    connect(sockt,&QTcpSocket::stateChanged,this,&MainWindow::on_socket_state_changed);
    connect(sockt,&QTcpSocket::disconnected,this,&MainWindow::on_socket_disconnected);
    connect(sockt,&QTcpSocket::readyRead,this,&MainWindow::on_socket_readyread);
    connect(sockt,&QTcpSocket::errorOccurred,this,&MainWindow::on_socket_error);


    stdinNotifier = new QSocketNotifier(fileno(stdin), QSocketNotifier::Read, this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btn_prev_pressed()
{
    ui->stackedWidget->setCurrentIndex(PAGE_1);
}


void MainWindow::on_btn_next_pressed()
{
    ui->stackedWidget->setCurrentIndex(PAGE_2);
}


void MainWindow::on_btn_restart_pressed()
{
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "System Restart",
                                  "Are you sure you want to restart the application?",
                                  QMessageBox::Yes | QMessageBox::No);

    // if the user pressed yes
    if (reply == QMessageBox::Yes) {
        // start a new version
        QProcess::startDetached(QApplication::applicationFilePath(), QStringList());
        // stop the current
        QApplication::quit();
    }
}


void MainWindow::on_slider_speed_valueChanged(int value)
{
    QString val = QString("Speed: %1%").arg(value);
    ui->lbl_speed_val->clear();
    ui->lbl_speed_val->setText(val);
}




void MainWindow::on_btn_connect_pressed()
{
    QString server_ip = ui->line_ip->text();
    qint16 server_port = ui->line_port->text().toInt();

    ui->lbl_status->setText("Connecting....");
    ui->lbl_status->setStyleSheet("background-color: #00b300; color: white; font-size: 16px; border-radius: 5px; padding: 5px;");
    sockt->connectToHost(server_ip, server_port);
}

void MainWindow::on_socket_connected()
{
    delay(2000);
    ui->lbl_status->setText("Connected to server.");
    ui->lbl_status->setStyleSheet("background-color: #00b300; color: white; font-size: 16px; border-radius: 5px; padding: 5px;");
    delay(2000);
    ui->lbl_status->clear();
    ui->lbl_status->setStyleSheet("background-color: transparent; border: none;");
    ui->stackedWidget->setCurrentIndex(PAGE_1);

    ui->txt_log->append( "✅ Connected to server.");
    ui->txt_log->append( "Enter command number:");
    ui->txt_log->append( "1: MOTOR_ON | 2: MOTOR_OFF | 3: GET_TEMP | 4: GET_HUMI | 5: GET_SOIL | 6: GET_RAIN | 7: GET_THRESHOLD");
}

void MainWindow::on_socket_readyread()
{
    while(sockt->canReadLine())
    {
        QByteArray data = sockt->readLine();
        QString response = QString::fromUtf8(data).trimmed();
        qDebug() << "Response" << response;
        if(response.contains(":"))
        {
            QStringList list = response.split(":");
            if(list.size() < 2) return;
            QString cmd = list[0].toUpper();
            QString value = list[1];

            if(cmd == "TEMP")
            {
                QString data = "🌡️ " + value + "°C";
                ui->lbl_temp_val->clear();
                ui->lbl_temp_val->setText(data);
            }
            else if(cmd == "MOIS")
            {
                qint8 val = value.toInt();
                ui->bar_soil->setValue(val);
                if(val < threshold)
                {
                    ui->bar_soil->setStyleSheet(
                        "QProgressBar { "
                        "   border: 1px solid #ff4444; " /* حدود حمراء */
                        "   border-radius: 10px; "
                        "   background-color: rgba(0, 0, 0, 0.6); "
                        "   text-align: center; "
                        "   color: #ff4444; " /* لون النص أحمر */
                        "} "
                        "QProgressBar::chunk { "
                        "   background-color: qlineargradient(spread:pad, x1:0, y1:1, x2:0, y2:0, "
                        "       stop:0 rgba(200, 0, 0, 255), "   /* أحمر غامق */
                        "       stop:1 rgba(255, 80, 80, 255)); " /* أحمر فاتح */
                        "   border-radius: 8px; "
                        "   margin: 3px; "
                        "}"
                        );
                }
                else
                {
                    ui->bar_soil->setStyleSheet(
                        "QProgressBar { "
                        "   border: 1px solid #44ff44; " /* حدود خضراء ساطعة */
                        "   border-radius: 10px; "
                        "   background-color: rgba(0, 0, 0, 0.6); "
                        "   text-align: center; "
                        "   color: #44ff44; " /* لون النص أخضر */
                        "} "
                        "QProgressBar::chunk { "
                        "   background-color: qlineargradient(spread:pad, x1:0, y1:1, x2:0, y2:0, "
                        "       stop:0 rgba(0, 200, 0, 255), "   /* أخضر غامق للأسفل */
                        "       stop:1 rgba(80, 255, 80, 255)); " /* أخضر فاتح للأعلى */
                        "   border-radius: 8px; "
                        "   margin: 3px; "
                        "}"
                    );
                }

            }
            else if(cmd == "HUM")
            {
                QString data = "💧 " + value + "%";
                ui->lbl_hum_val->clear();
                ui->lbl_hum_val->setText(data);
            }
            else if(cmd == "RAIN")
            {
                qint8 val = value.toInt();
                if(val)
                {
                    ui->lbl_rain_status->clear();
                    ui->lbl_rain_status->setText("RAINING️ ⛈️");
                }
                else
                {
                    ui->lbl_rain_status->clear();
                    ui->lbl_rain_status->setText("NO RAIN ☀️");
                }
            }
            else if(cmd == "MOTOR")
            {
                qint8 val = value.toInt();
                bool isOn = (val == 1);

                ui->btn_pump_toggle->blockSignals(true);

                ui->btn_pump_toggle->setChecked(isOn);

                if (isOn) {
                    ui->lbl_pump_status->setText("PUMP ON 🟢️");
                    ui->btn_pump_toggle->setText("🛑 STOP PUMP");
                    ui->btn_pump_toggle->setStyleSheet("background-color: rgba(0, 255, 127, 0.2); border: 2px solid #00ff7f; color: #00ff7f; border-radius: 15px; font-size: 24px; font-weight: bold;");
                } else {
                    ui->lbl_pump_status->setText("PUMP OFF 🛑");
                    ui->btn_pump_toggle->setText("⚙️ START PUMP");
                    ui->btn_pump_toggle->setStyleSheet("background-color: rgba(255, 255, 255, 0.05); border: 2px solid #555; color: #ddd; border-radius: 15px; font-size: 24px; font-weight: bold;");
                }

                ui->btn_pump_toggle->blockSignals(false);
            }
            else if(cmd == "MOIS_LOW")
            {
                qint8 val = value.toInt();
                ui->bar_soil->setValue(val);
                ui->bar_soil->setStyleSheet(
                    "QProgressBar { "
                    "   border: 1px solid #ff4444; " /* حدود حمراء */
                    "   border-radius: 10px; "
                    "   background-color: rgba(0, 0, 0, 0.6); "
                    "   text-align: center; "
                    "   color: #ff4444; " /* لون النص أحمر */
                    "} "
                    "QProgressBar::chunk { "
                    "   background-color: qlineargradient(spread:pad, x1:0, y1:1, x2:0, y2:0, "
                    "       stop:0 rgba(200, 0, 0, 255), "   /* أحمر غامق */
                    "       stop:1 rgba(255, 80, 80, 255)); " /* أحمر فاتح */
                    "   border-radius: 8px; "
                    "   margin: 3px; "
                    "}"
                    );
            }
            else if(cmd == "THRESHOLD")
            {
                QString data = "Threshold    " + value +"%";
                threshold = value.toInt();
                ui->lbl_soil_value->setText(data);
            }
        }
        qInfo() << "Server Says: " << response;
    }
}

void MainWindow::on_socket_state_changed(QAbstractSocket::SocketState socketState)
{

}

void MainWindow::on_socket_disconnected()
{
    ui->stackedWidget->setCurrentIndex(PAGE_0);
    qInfo() << "Server has been disconnected!";
    ui->lbl_status->setText("Server disconnected.");
    ui->lbl_status->setStyleSheet("background-color: #ff4444; color: white; font-size: 16px; border-radius: 5px; padding: 5px;");
    delay(500);
    ui->lbl_status->clear();
    ui->lbl_status->setStyleSheet("background-color: transparent; border: none;");
}

void MainWindow::on_socket_error(QAbstractSocket::SocketError socketError)
{
    switch (socketError) {
    case QAbstractSocket::ConnectionRefusedError:
            ui->lbl_status->setText("Connection refused error.");
            ui->lbl_status->setStyleSheet("background-color: #ff4444; color: white; font-size: 16px; border-radius: 5px; padding: 5px;");
        break;
    case QAbstractSocket::HostNotFoundError:
        ui->lbl_status->setText("Host Not Found Error.");
        ui->lbl_status->setStyleSheet("background-color: #ff4444; color: white; font-size: 16px; border-radius: 5px; padding: 5px;");
        break;
    case QAbstractSocket::SocketTimeoutError:
        ui->lbl_status->setText("Socket Timeout Error.");
        ui->lbl_status->setStyleSheet("background-color: #ff4444; color: white; font-size: 16px; border-radius: 5px; padding: 5px;");
        break;
    case QAbstractSocket::RemoteHostClosedError:
        ui->lbl_status->setText("Remote Host Closed Error.");
        ui->lbl_status->setStyleSheet("background-color: #ff4444; color: white; font-size: 16px; border-radius: 5px; padding: 5px;");
        break;
    default:
        break;
    }
    delay(2000);
    ui->lbl_status->clear();
    ui->lbl_status->setStyleSheet("background-color: transparent; border: none;");
}

void MainWindow::delay(int milliseconds)
{
    QEventLoop loop;
    QTimer::singleShot(milliseconds, &loop, &QEventLoop::quit);
    loop.exec();
}




void MainWindow::on_btn_pump_toggle_toggled(bool checked)
{
    if (checked) {
        sockt->write("MOTOR_ON");

        ui->btn_pump_toggle->setText("🛑 STOP PUMP");

        ui->btn_pump_toggle->setStyleSheet(
            "background-color: rgba(0, 255, 127, 0.2);" // خلفية خضراء شفافة
            "border: 2px solid #00ff7f;"            // برواز أخضر نيون
            "color: #00ff7f;"                       // كلام أخضر
            "border-radius: 15px;"
            "font-size: 24px; font-weight: bold;"
            );
        m_state = true;
        ui->txt_log->append("-> Command Sent: PUMP ON");
    }
    else {

        sockt->write("MOTOR_OFF");

        ui->btn_pump_toggle->setText("⚙️ START PUMP");

        ui->btn_pump_toggle->setStyleSheet(
            "background-color: rgba(255, 255, 255, 0.05);" // خلفية باهتة
            "border: 2px solid #555;"                 // برواز رمادي
            "color: #ddd;"                            // كلام رمادي فاتح
            "border-radius: 15px;"
            "font-size: 24px; font-weight: bold;"
            );
        m_state=false;
        ui->txt_log->append("-> Command Sent: PUMP OFF");
    }
}


void MainWindow::on_txt_command_returnPressed()
{
    QString line = ui->txt_command->text();
    ui->txt_log->append("-> Command sent: "+ line);
    sockt->write(line.toUtf8());
    ui->txt_command->clear();
}

