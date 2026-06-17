#include "pagestats.h"
#include "mockdata.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFrame>
#include <QHeaderView>
#include <QRandomGenerator>

static QFrame *createStatCard(const QString &icon, const QString &title,
                              const QString &color, QLabel *&valueLabel)
{
    auto *card = new QFrame;
    card->setStyleSheet(QString(
        "QFrame { background-color: #1e293b; border: 1px solid #334155; "
        "border-radius: 12px; border-left: 4px solid %1; }").arg(color));
    card->setMinimumHeight(110);

    auto *layout = new QVBoxLayout(card);
    layout->setContentsMargins(20, 16, 20, 16);
    layout->setSpacing(8);

    auto *iconLabel = new QLabel(icon + "  " + title);
    iconLabel->setObjectName("statLabel");
    iconLabel->setStyleSheet("color: #94a3b8; font-size: 13px; background: transparent; border: none;");
    layout->addWidget(iconLabel);

    valueLabel = new QLabel("--");
    valueLabel->setObjectName("statValue");
    valueLabel->setStyleSheet(QString(
        "color: %1; font-size: 32px; font-weight: bold; "
        "background: transparent; border: none;").arg(color));
    layout->addWidget(valueLabel);

    return card;
}

PageStats::PageStats(QWidget *parent)
    : QWidget(parent)
{
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 20, 24, 20);
    mainLayout->setSpacing(16);

    // 页面标题
    auto *titleLabel = new QLabel("📊  数据统计");
    titleLabel->setObjectName("pageTitle");
    mainLayout->addWidget(titleLabel);

    // 统计卡片行
    auto *cardsLayout = new QHBoxLayout;
    cardsLayout->setSpacing(16);

    cardsLayout->addWidget(createStatCard("👥", "总人数", "#06b6d4", m_totalLabel));
    cardsLayout->addWidget(createStatCard("✅", "今日打卡", "#22c55e", m_todayLabel));
    cardsLayout->addWidget(createStatCard("⚠️", "迟到人数", "#f59e0b", m_lateLabel));
    cardsLayout->addWidget(createStatCard("📈", "出勤率", "#8b5cf6", m_rateLabel));

    mainLayout->addLayout(cardsLayout);

    // 图表区域
    auto *chartLabel = new QLabel("📈  本周出勤趋势");
    chartLabel->setObjectName("sectionTitle");
    mainLayout->addWidget(chartLabel);

    auto *chartCard = new QFrame;
    chartCard->setStyleSheet(
        "QFrame { background-color: #1e293b; border: 1px solid #334155; border-radius: 12px; }");
    auto *chartLayout = new QVBoxLayout(chartCard);
    chartLayout->setContentsMargins(16, 16, 16, 16);

    m_chart = new ChartWidget;
    m_chart->setMinimumHeight(220);
    m_chart->setBarColor(QColor(6, 182, 212));
    chartLayout->addWidget(m_chart);

    mainLayout->addWidget(chartCard);

    // 迟到/缺勤提醒
    auto *alertLabel = new QLabel("⚠️  迟到人员统计");
    alertLabel->setObjectName("sectionTitle");
    mainLayout->addWidget(alertLabel);

    m_alertTable = new QTableWidget;
    m_alertTable->setColumnCount(4);
    m_alertTable->setHorizontalHeaderLabels({"姓名", "工号", "部门", "迟到次数"});
    m_alertTable->horizontalHeader()->setStretchLastSection(true);
    m_alertTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_alertTable->verticalHeader()->setVisible(false);
    m_alertTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_alertTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_alertTable->setAlternatingRowColors(true);
    m_alertTable->setShowGrid(false);
    m_alertTable->setMaximumHeight(200);
    mainLayout->addWidget(m_alertTable);

    mainLayout->addStretch();

    updateStats();
}

void PageStats::updateStats()
{
    const auto &emps = MockData::instance().employees();
    const auto &records = MockData::instance().records();

    // 总人数
    m_totalLabel->setText(QString::number(emps.size()));

    // 今日打卡数
    QDate today = QDate::currentDate();
    int todayCount = 0;
    int lateCount = 0;
    QHash<QString, int> lateMap;  // name -> late count

    for (const auto &r : records) {
        if (r.dateTime.date() == today)
            todayCount++;
        if (r.status == AttendanceRecord::Late) {
            lateCount++;
            lateMap[r.name]++;
        }
    }

    // 如果今天没有记录，用最近一天的数据
    if (todayCount == 0) {
        for (const auto &r : records) {
            if (r.dateTime.date() == records.first().dateTime.date())
                todayCount++;
        }
    }

    m_todayLabel->setText(QString::number(todayCount));
    m_lateLabel->setText(QString::number(lateCount));

    // 出勤率
    double rate = emps.size() > 0 ? (double)todayCount / emps.size() * 100.0 : 0;
    m_rateLabel->setText(QString::number(rate, 'f', 1) + "%");

    // 本周出勤趋势（模拟数据）
    QVector<BarData> weekData;
    QString dayNames[] = {"周一", "周二", "周三", "周四", "周五", "周六", "周日"};
    QDate baseDate = QDate::currentDate();
    int dow = baseDate.dayOfWeek();
    Q_UNUSED(dow);

    auto *rng = QRandomGenerator::global();
    for (int i = 0; i < 7; ++i) {
        BarData bar;
        bar.label = dayNames[i];
        if (i < 5) {
            bar.value = 18 + rng->bounded(8);  // 工作日 18-25 人
        } else {
            bar.value = 2 + rng->bounded(5);   // 周末 2-6 人
        }
        weekData.append(bar);
    }
    m_chart->setData(weekData);

    // 迟到统计表格
    QVector<QPair<QString, int>> lateList;
    for (auto it = lateMap.begin(); it != lateMap.end(); ++it)
        lateList.append({it.key(), it.value()});

    std::sort(lateList.begin(), lateList.end(),
              [](const QPair<QString, int> &a, const QPair<QString, int> &b) { return a.second > b.second; });

    // 限制显示前 10 名
    int showCount = qMin(10, lateList.size());
    m_alertTable->setRowCount(showCount);

    for (int i = 0; i < showCount; ++i) {
        const auto &entry = lateList[i];
        // 查找员工信息
        QString cardId, dept;
        for (const auto &e : emps) {
            if (e.name == entry.first) {
                cardId = QString::number(e.id);
                dept = e.department;
                break;
            }
        }

        auto *nameItem = new QTableWidgetItem(entry.first);
        auto *idItem = new QTableWidgetItem(cardId);
        auto *deptItem = new QTableWidgetItem(dept);
        auto *countItem = new QTableWidgetItem(QString::number(entry.second));

        nameItem->setTextAlignment(Qt::AlignCenter);
        idItem->setTextAlignment(Qt::AlignCenter);
        deptItem->setTextAlignment(Qt::AlignCenter);
        countItem->setTextAlignment(Qt::AlignCenter);
        countItem->setForeground(QColor("#f59e0b"));

        m_alertTable->setItem(i, 0, nameItem);
        m_alertTable->setItem(i, 1, idItem);
        m_alertTable->setItem(i, 2, deptItem);
        m_alertTable->setItem(i, 3, countItem);
    }
}
