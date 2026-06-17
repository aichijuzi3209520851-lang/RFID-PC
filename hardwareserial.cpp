#include "hardwareserial.h"

#include <QIODevice>
#include <QRegularExpression>

HardwareSerial::HardwareSerial(QObject *parent)
    : QObject(parent)
{
    connect(&m_serial, &QSerialPort::readyRead, this, &HardwareSerial::onReadyRead);
    connect(&m_serial, &QSerialPort::errorOccurred, this, &HardwareSerial::onErrorOccurred);
}

bool HardwareSerial::open(const QString &portName, int baudRate)
{
    if (m_serial.isOpen())
        m_serial.close();

    m_buffer.clear();
    m_serial.setPortName(portName);
    m_serial.setBaudRate(baudRate);
    m_serial.setDataBits(QSerialPort::Data8);
    m_serial.setParity(QSerialPort::NoParity);
    m_serial.setStopBits(QSerialPort::OneStop);
    m_serial.setFlowControl(QSerialPort::NoFlowControl);

    if (!m_serial.open(QIODevice::ReadWrite)) {
        emit connectionChanged(false, m_serial.errorString());
        return false;
    }

    emit connectionChanged(true, QString("已连接：%1").arg(portName));
    return true;
}

void HardwareSerial::close()
{
    const QString name = m_serial.portName();
    if (m_serial.isOpen())
        m_serial.close();
    emit connectionChanged(false, name.isEmpty() ? "已断开" : QString("已断开：%1").arg(name));
}

bool HardwareSerial::isOpen() const
{
    return m_serial.isOpen();
}

QString HardwareSerial::portName() const
{
    return m_serial.portName();
}

void HardwareSerial::sendToSTM32(const QString &line)
{
    if (!m_serial.isOpen())
        return;
    m_serial.write((line + "\r\n").toUtf8());
    m_serial.flush();
    emit lineReceived(QString::fromUtf8("\xe2\x86\x92 TX: ") + line.left(80));
}

void HardwareSerial::onReadyRead()
{
    m_buffer.append(m_serial.readAll());

    int newline = -1;
    while ((newline = m_buffer.indexOf('\n')) >= 0) {
        const QByteArray rawLine = m_buffer.left(newline);
        m_buffer.remove(0, newline + 1);

        const QString line = QString::fromLatin1(rawLine).trimmed();
        if (!line.isEmpty())
            handleLine(line);
    }
}

void HardwareSerial::onErrorOccurred(QSerialPort::SerialPortError error)
{
    if (error == QSerialPort::NoError)
        return;

    if (error == QSerialPort::ResourceError || error == QSerialPort::PermissionError) {
        const QString message = m_serial.errorString();
        if (m_serial.isOpen())
            m_serial.close();
        emit connectionChanged(false, message);
    }
}

void HardwareSerial::handleLine(const QString &line)
{
    emit lineReceived(line);

    static const QRegularExpression cardPattern("^CARD\\s*,\\s*([0-9A-Fa-f]{8})$");
    const QRegularExpressionMatch match = cardPattern.match(line);
    if (!match.hasMatch())
        return;

    emit cardScanned(match.captured(1).toUpper());
}
