#ifndef HARDWARESERIAL_H
#define HARDWARESERIAL_H

#include <QObject>
#include <QSerialPort>

class HardwareSerial : public QObject
{
    Q_OBJECT

public:
    explicit HardwareSerial(QObject *parent = nullptr);

    bool open(const QString &portName, int baudRate = 115200);
    void close();
    bool isOpen() const;
    QString portName() const;
    void sendToSTM32(const QString &line);

signals:
    void cardScanned(const QString &cardId);
    void lineReceived(const QString &line);
    void connectionChanged(bool connected, const QString &message);

private slots:
    void onReadyRead();
    void onErrorOccurred(QSerialPort::SerialPortError error);

private:
    void handleLine(const QString &line);

    QSerialPort m_serial;
    QByteArray m_buffer;
};

#endif // HARDWARESERIAL_H
