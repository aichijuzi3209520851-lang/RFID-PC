#ifndef THINGSCLOUD_H
#define THINGSCLOUD_H

#include <QObject>

#include "mockdata.h"

class HardwareSerial;

class ThingsCloud : public QObject
{
    Q_OBJECT
public:
    explicit ThingsCloud(QObject *parent = nullptr);

    void setSerial(HardwareSerial *serial) { m_serial = serial; }
    void uploadAttendanceRecord(const AttendanceRecord &record);
    void uploadEmployeeList();

signals:
    void uploadResult(bool success, const QString &message);

private:
    QString buildRecordJson(const AttendanceRecord &record);
    QString buildEmployeeJson();

    HardwareSerial *m_serial = nullptr;
    int m_nextSequence = 1;
};

#endif // THINGSCLOUD_H
