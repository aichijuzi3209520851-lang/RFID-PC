#include "thingscloud.h"

#include "hardwareserial.h"

#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>

ThingsCloud::ThingsCloud(QObject *parent)
    : QObject(parent)
{
}

void ThingsCloud::uploadAttendanceRecord(const AttendanceRecord &record)
{
    if (!m_serial || !m_serial->isOpen())
        return;

    QString json = buildRecordJson(record);
    QString cmd = QStringLiteral("MQTT,%1").arg(json);
    m_serial->sendToSTM32(cmd);
    emit uploadResult(true, QStringLiteral("sent via serial"));
}

void ThingsCloud::uploadEmployeeList()
{
}

QString ThingsCloud::buildRecordJson(const AttendanceRecord &record)
{
    QJsonObject obj;
    obj["rfid_uid"] = record.cardId;
    obj["rfid_employee_no"] = QString::number(record.employeeId);
    obj["rfid_employee_name"] = record.name;
    obj["rfid_department"] = record.department;
    obj["rfid_result"] = (record.result == AttendanceRecord::CheckIn)
                             ? QStringLiteral("CHECKIN")
                             : QStringLiteral("CHECKOUT");

    QString statusStr;
    switch (record.status) {
    case AttendanceRecord::Normal:      statusStr = QStringLiteral("normal"); break;
    case AttendanceRecord::Late:        statusStr = QStringLiteral("late"); break;
    case AttendanceRecord::EarlyLeave:  statusStr = QStringLiteral("early_leave"); break;
    case AttendanceRecord::Unregistered: statusStr = QStringLiteral("unregistered"); break;
    }
    obj["rfid_status"] = statusStr;

    obj["rfid_checkin_time"] = record.checkinTime.isValid()
                                   ? record.checkinTime.toString("yyyy-MM-dd HH:mm:ss")
                                   : QString();
    obj["rfid_checkout_time"] = record.checkoutTime.isValid()
                                    ? record.checkoutTime.toString("yyyy-MM-dd HH:mm:ss")
                                    : QString();
    obj["rfid_date"] = record.dateTime.date().toString("yyyy-MM-dd");
    obj["rfid_seq"] = m_nextSequence++;
    obj["rfid_device"] = QStringLiteral("qt_desktop_01");

    return QString::fromUtf8(QJsonDocument(obj).toJson(QJsonDocument::Compact));
}

QString ThingsCloud::buildEmployeeJson()
{
    return QString();
}
