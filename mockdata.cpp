#include "mockdata.h"
#include <QRandomGenerator>

MockData &MockData::instance()
{
    static MockData inst;
    return inst;
}

MockData::MockData()
{
    generateEmployees();
    generateRecords();
}

void MockData::generateEmployees()
{
    struct Entry { const char *name; const char *dept; };
    static const Entry entries[] = {
        {"张伟", "技术部"}, {"李娜", "市场部"}, {"王芳", "财务部"}, {"刘洋", "技术部"},
        {"陈静", "人事部"}, {"杨磊", "技术部"}, {"赵敏", "市场部"}, {"黄勇", "运营部"},
        {"周婷", "财务部"}, {"吴强", "技术部"}, {"徐明", "运营部"}, {"孙丽", "人事部"},
        {"马超", "技术部"}, {"朱琳", "市场部"}, {"胡军", "运营部"}, {"郭敏", "财务部"},
        {"何平", "技术部"}, {"林峰", "市场部"}, {"罗佳", "人事部"}, {"梁杰", "技术部"},
        {"宋雅", "财务部"}, {"郑浩", "运营部"}, {"谢宁", "市场部"}, {"韩冰", "技术部"},
        {"唐辉", "人事部"},
    };

    const int count = sizeof(entries) / sizeof(entries[0]);
    m_employees.resize(count);
    for (int i = 0; i < count; ++i) {
        m_employees[i].id = 2024001 + i;
        m_employees[i].name = QString::fromUtf8(entries[i].name);
        m_employees[i].department = QString::fromUtf8(entries[i].dept);
        // 生成模拟 RFID 卡号 (8 位十六进制)
        m_employees[i].cardId = QString("%1").arg(
            0xA0000001 + i, 8, 16, QChar('0')).toUpper();
    }
}

void MockData::generateRecords()
{
    auto *rng = QRandomGenerator::global();
    QDateTime base = QDateTime::currentDateTime().addDays(-6);

    for (int day = 0; day < 7; ++day) {
        QDateTime dayStart = base.addDays(day);
        // 跳过周末
        if (dayStart.date().dayOfWeek() > 5)
            continue;

        for (const auto &emp : m_employees) {
            // 80% 出勤率
            if (rng->bounded(100) < 20)
                continue;

            AttendanceRecord rec;
            rec.employeeId = emp.id;
            rec.name = emp.name;
            rec.cardId = emp.cardId;
            rec.department = emp.department;

            // 打卡时间：8:00 前后 30 分钟
            int offsetMin = rng->bounded(-10, 40);
            rec.dateTime = dayStart.addSecs(8 * 3600 + offsetMin * 60);

            rec.status = (offsetMin <= 0) ? AttendanceRecord::Normal : AttendanceRecord::Late;

            m_records.append(rec);
        }
    }

    // 按时间降序排列
    std::sort(m_records.begin(), m_records.end(),
              [](const AttendanceRecord &a, const AttendanceRecord &b) {
                  return a.dateTime > b.dateTime;
              });
}

AttendanceRecord MockData::simulateSwipe()
{
    auto *rng = QRandomGenerator::global();
    const auto &emp = m_employees[rng->bounded(m_employees.size())];

    AttendanceRecord rec;
    rec.employeeId = emp.id;
    rec.name = emp.name;
    rec.cardId = emp.cardId;
    rec.department = emp.department;
    rec.dateTime = QDateTime::currentDateTime();

    QTime now = QTime::currentTime();
    rec.status = (now.hour() < 8 || (now.hour() == 8 && now.minute() == 0))
                     ? AttendanceRecord::Normal
                     : AttendanceRecord::Late;

    // 插入到记录列表头部
    m_records.prepend(rec);
    return rec;
}
