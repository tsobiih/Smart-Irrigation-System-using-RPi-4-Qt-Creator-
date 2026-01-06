/* --- Client_Handler.cpp --- */

/* ------------------------------------------
author: Tarek
date: 11/30/2025
------------------------------------------ */

#include "Client_Handler.h"

Client_Handler::Client_Handler(qintptr socketDescriptor, DbusServices *m_dbus, QObject *parent)
    : QObject(parent), m_socketDescriptor(socketDescriptor), dbus(m_dbus)
{
    qDebug() << "Client handler constructor";
}

void Client_Handler::run()
{
    QTcpSocket socket;
    if (!socket.setSocketDescriptor(m_socketDescriptor))
    {
        qWarning() << "Failed to set socket Descriptor";
        return;
    }

    auto sendToClient = [&](QString msg)
    {
        if (socket.state() == QTcpSocket::ConnectedState)
        {
            // إضافة سطر جديد وبعت الرسالة
            socket.write((msg + "\n").toUtf8());

            // إجبار البيانات على الخروج فوراً
            socket.flush();

            // تأخير بسيط جداً (20 مللي ثانية) عشان يفصل الباكتات عن بعض
            // ده اللي هيخلي الرسايل توصلك "واحدة واحدة" ومنظمة
            QThread::msleep(20);
        }
    };
    sendToClient("HUM:" + QString::number(dbus->getHumidity()));
    sendToClient("TEMP:" + QString::number(dbus->getTemperature()));
    sendToClient("MOIS:" + QString::number(dbus->getSoilMoisture()));
    sendToClient("MOTOR:" + QString::number(dbus->getMotorState()));
    sendToClient("RAIN:" + dbus->getRainState());
    sendToClient("THRESHOLD:" + QString::number(dbus->getThreshold()));
    QEventLoop loop;

    // humidity changed
    QObject::connect(dbus, &DbusServices::humidityChanged, &socket, [&](double hum)
                     {
        if (socket.state() == QTcpSocket::ConnectedState)
        {
            QString msg = "HUM:" + QString::number(hum) + "\n";
            qDebug() << msg;
            sendToClient(msg);
        } });

    // temperature changed
    QObject::connect(dbus, &DbusServices::temperatureChanged, &socket, [&](double temp)
                     {
        if (socket.state() == QTcpSocket::ConnectedState)
        {
            QString msg = "TEMP:" + QString::number(temp) + "\n";
            qDebug() << msg;
            sendToClient(msg);
        } });

    // rain state changed
    QObject::connect(dbus, &DbusServices::rainChanged, &socket, [&](bool isRaining)
                     {
        if (socket.state() == QTcpSocket::ConnectedState)
        {
            QString msg = "RAIN:" + QString::number(isRaining) + "\n";
            qDebug() << msg;
            sendToClient(msg);
        } });

    // motor state changed
    QObject::connect(dbus, &DbusServices::motorStateChanged, &socket, [&](bool m_state)
                     {
        if (socket.state() == QTcpSocket::ConnectedState)
        {
            QString msg = "MOTOR:" + QString::number(m_state) + "\n";
            qDebug() << msg;
            sendToClient(msg);
        } });

    // moisture low
    QObject::connect(dbus, &DbusServices::moistureLow, &socket, [&](int moisture)
                     {
        if (socket.state() == QTcpSocket::ConnectedState)
        {
            QString msg = "MOIS_LOW:" + QString::number(moisture) + "\n";
            qDebug() << msg;
            sendToClient(msg);
        } });

    // moisture changed
    QObject::connect(dbus, &DbusServices::moistureChanged, &socket, [&](int newMoisture)
                     {
        if (socket.state() == QTcpSocket::ConnectedState)
        {
            QString msg = "MOIS:" + QString::number(newMoisture) + "\n";
            qDebug() << msg;
            sendToClient(msg);
        } });

    QObject::connect(&socket, &QTcpSocket::connected, [&]()
                     {
        qInfo() << "Client Connected.";
        QString msg = "HUM:" + QString::number(dbus->getHumidity()) + "\n";
        usleep(100);
        msg = "TEMP:" + QString::number(dbus->getTemperature()) + "\n";
        usleep(100);
        msg = "MOIS:" + QString::number(dbus->getSoilMoisture()) + "\n";
        usleep(100);
        msg = "MOTOR:" + QString::number(dbus->getMotorState()) + "\n";
        usleep(100);
        msg = "RAIN:" + dbus->getRainState() + "\n";
        usleep(100);
        msg = "THRESHOLD:" + QString::number(dbus->getThreshold()) + "\n";
        usleep(100); });

    QObject::connect(&socket, &QTcpSocket::readyRead, [&]()
                     {
        QByteArray data = socket.readAll();
        QString msg = QString::fromUtf8(data).trimmed();
        qInfo() << "Client says: " << msg;
        QString replyText;
        // handle the msg in if statements
        if (msg == "MOTOR_ON")
        {
            bool state = dbus->mTurnON();
            if (state)
                replyText = "Motor turned ON";
            else
                replyText = "Failed to turn ON motor!";
        }
        else if (msg == "MOTOR_OFF")
        {
            bool state = dbus->mTurnOFF();
            if (state)
                replyText = "Motor turned OFF";
            else
                replyText = "Failed to turn OFF motor!";
        }
        else if (msg == "GET_TEMP")
        {
            replyText = QString::number(dbus->getTemperature());
        }
        else if (msg == "GET_HUMI")
        {
            replyText = QString::number(dbus->getHumidity());
        }
        else if (msg == "GET_SOIL")
        {
            replyText = "Moisture :" + QString::number(dbus->getSoilMoisture());
        }
        else if (msg == "GET_RAIN")
        {
            replyText = "Rain: " + dbus->getRainState();
        }
        else if (msg == "GET_THRESHOLD")
        {
            replyText = "New Threshold : " + QString::number(dbus->getThreshold());
        }
        else if (msg.contains(":"))
        {
            QStringList part = msg.split(":");
            QString command = part[0];
            int value = part[1].toInt();

            if (command == "SET_THRESHOLD")
                replyText = dbus->setThreshold(value);
        }
        else if (msg == "GET_MOTOR")
        {
            replyText = "MOTOR:" + QString::number(dbus->getMotorState());
        }
        else
        {
            replyText = "Unknown command";
        }

        socket.write(replyText.toUtf8() + "\n"); });
    QObject::connect(&socket, &QTcpSocket::disconnected, [&]()
                     {
        qInfo() << "Client Disconnected.";
        loop.quit(); });
    loop.exec();
}
