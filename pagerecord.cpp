#include "pagerecord.h"
#include "mockdata.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QFrame>

PageRecord::PageRecord(QWidget *parent)
    : QWidget(parent)
{
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 20, 24, 20);
    mainLayout->setSpacing(16);

    // 页面标题
    auto *titleLabel = new QLabel("📋  打卡记录");
    titleLabel->setObjectName("pageTitle");
    mainLayout->addWidget(titleLabel);

    // 搜索栏卡片
    auto *filterCard = new QFrame;
    filterCard->setStyleSheet(
        "QFrame { background-color: #1e293b; border: 1px solid #334155; border-radius: 12px; }");
    auto *filterLayout = new QHBoxLayout(filterCard);
    filterLayout->setContentsMargins(16, 12, 16, 12);
    filterLayout->setSpacing(12);

    auto addLabel = [&](const QString &text) {
        auto *lbl = new QLabel(text);
        lbl->setObjectName("subtitle");
        lbl->setStyleSheet("color: #94a3b8; font-size: 13px; background: transparent; border: none;");
        filterLayout->addWidget(lbl);
    };

    addLabel("从");
    m_dateFrom = new QDateEdit(QDate::currentDate().addDays(-7));
    m_dateFrom->setCalendarPopup(true);
    m_dateFrom->setDisplayFormat("yyyy-MM-dd");
    m_dateFrom->setFixedWidth(130);
    filterLayout->addWidget(m_dateFrom);

    addLabel("到");
    m_dateTo = new QDateEdit(QDate::currentDate());
    m_dateTo->setCalendarPopup(true);
    m_dateTo->setDisplayFormat("yyyy-MM-dd");
    m_dateTo->setFixedWidth(130);
    filterLayout->addWidget(m_dateTo);

    addLabel("部门");
    m_deptCombo = new QComboBox;
    m_deptCombo->addItem("全部");
    m_deptCombo->addItems({"技术部", "市场部", "财务部", "人事部", "运营部"});
    m_deptCombo->setFixedWidth(110);
    filterLayout->addWidget(m_deptCombo);

    addLabel("搜索");
    m_searchEdit = new QLineEdit;
    m_searchEdit->setPlaceholderText("姓名或卡号...");
    m_searchEdit->setFixedWidth(160);
    filterLayout->addWidget(m_searchEdit);

    auto *searchBtn = new QPushButton("🔍 查询");
    searchBtn->setObjectName("primaryBtn");
    filterLayout->addWidget(searchBtn);
    filterLayout->addStretch();

    mainLayout->addWidget(filterCard);

    // 表格
    m_table = new QTableWidget;
    m_table->setColumnCount(6);
    m_table->setHorizontalHeaderLabels({"序号", "姓名", "卡号", "部门", "打卡时间", "状态"});
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_table->verticalHeader()->setVisible(false);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setAlternatingRowColors(true);
    m_table->setShowGrid(false);
    mainLayout->addWidget(m_table);

    // 分页栏
    auto *pageLayout = new QHBoxLayout;
    pageLayout->setContentsMargins(0, 4, 0, 0);

    m_prevBtn = new QPushButton("◀ 上一页");
    m_prevBtn->setObjectName("primaryBtn");
    m_pageLabel = new QLabel("第 1 页");
    m_pageLabel->setObjectName("subtitle");
    m_pageLabel->setAlignment(Qt::AlignCenter);
    m_pageLabel->setStyleSheet("color: #94a3b8; background: transparent; font-size: 13px;");
    m_nextBtn = new QPushButton("下一页 ▶");
    m_nextBtn->setObjectName("primaryBtn");

    pageLayout->addStretch();
    pageLayout->addWidget(m_prevBtn);
    pageLayout->addWidget(m_pageLabel);
    pageLayout->addWidget(m_nextBtn);
    pageLayout->addStretch();
    mainLayout->addLayout(pageLayout);

    // 信号连接
    connect(searchBtn, &QPushButton::clicked, this, &PageRecord::onSearch);
    connect(m_prevBtn, &QPushButton::clicked, this, &PageRecord::onPrevPage);
    connect(m_nextBtn, &QPushButton::clicked, this, &PageRecord::onNextPage);

    // 初始加载
    onSearch();
}

void PageRecord::onSearch()
{
    applyFilters();
    m_currentPage = 0;
    loadPage();
}

void PageRecord::applyFilters()
{
    m_filtered.clear();
    const auto &records = MockData::instance().records();
    QDate from = m_dateFrom->date();
    QDate to = m_dateTo->date();
    QString keyword = m_searchEdit->text().trimmed();
    QString dept = m_deptCombo->currentText();

    for (const auto &r : records) {
        if (r.dateTime.date() < from || r.dateTime.date() > to)
            continue;
        if (dept != "全部" && r.department != dept)
            continue;
        if (!keyword.isEmpty() && !r.name.contains(keyword) && !r.cardId.contains(keyword))
            continue;

        RecordRow row;
        row.time = r.dateTime.toString("yyyy-MM-dd HH:mm:ss");
        row.name = r.name;
        row.cardId = r.cardId;
        row.dept = r.department;
        row.status = (r.status == AttendanceRecord::Normal) ? "正常" : "迟到";
        m_filtered.append(row);
    }
}

void PageRecord::loadPage()
{
    int totalPages = qMax(1, (m_filtered.size() + m_pageSize - 1) / m_pageSize);
    if (m_currentPage >= totalPages) m_currentPage = totalPages - 1;
    if (m_currentPage < 0) m_currentPage = 0;

    m_pageLabel->setText(QString("第 %1 / %2 页  (共 %3 条)")
                             .arg(m_currentPage + 1)
                             .arg(totalPages)
                             .arg(m_filtered.size()));
    m_prevBtn->setEnabled(m_currentPage > 0);
    m_nextBtn->setEnabled(m_currentPage < totalPages - 1);

    m_table->setRowCount(0);
    int start = m_currentPage * m_pageSize;
    int end = qMin(start + m_pageSize, m_filtered.size());

    for (int i = start; i < end; ++i) {
        const auto &r = m_filtered[i];
        int row = m_table->rowCount();
        m_table->insertRow(row);

        auto *idxItem = new QTableWidgetItem(QString::number(i + 1));
        auto *nameItem = new QTableWidgetItem(r.name);
        auto *cardItem = new QTableWidgetItem(r.cardId);
        auto *deptItem = new QTableWidgetItem(r.dept);
        auto *timeItem = new QTableWidgetItem(r.time);
        auto *statusItem = new QTableWidgetItem(r.status);

        idxItem->setTextAlignment(Qt::AlignCenter);
        nameItem->setTextAlignment(Qt::AlignCenter);
        cardItem->setTextAlignment(Qt::AlignCenter);
        deptItem->setTextAlignment(Qt::AlignCenter);
        timeItem->setTextAlignment(Qt::AlignCenter);
        statusItem->setTextAlignment(Qt::AlignCenter);

        if (r.status == "迟到")
            statusItem->setForeground(QColor("#f59e0b"));
        else
            statusItem->setForeground(QColor("#22c55e"));

        m_table->setItem(row, 0, idxItem);
        m_table->setItem(row, 1, nameItem);
        m_table->setItem(row, 2, cardItem);
        m_table->setItem(row, 3, deptItem);
        m_table->setItem(row, 4, timeItem);
        m_table->setItem(row, 5, statusItem);
    }
}

void PageRecord::onPrevPage()
{
    m_currentPage--;
    loadPage();
}

void PageRecord::onNextPage()
{
    m_currentPage++;
    loadPage();
}
