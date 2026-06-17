#ifndef MOCKDATA_H
#define MOCKDATA_H

#include <QString>
#include <QVector>
#include <QDateTime>

struct Employee {
    int id;
    QString name;
    QString cardId;     // RFID 卡号
    QString department;
};

struct AttendanceRecord {
    int employeeId;
    QString name;
    QString cardId;
    QString department;
    QDateTime dateTime;
    enum Status { Normal, Late, Absent } status;
};

class MockData
{
public:
    static MockData &instance();

    const QVector<Employee> &employees() const { return m_employees; }
    const QVector<AttendanceRecord> &records() const { return m_records; }

    // 模拟一次新的刷卡事件
    AttendanceRecord simulateSwipe();

private:
    MockData();
    void generateEmployees();
    void generateRecords();

    QVector<Employee> m_employees;
    QVector<AttendanceRecord> m_records;
};

#endif // MOCKDATA_H
