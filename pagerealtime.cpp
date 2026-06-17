#include "pagerealtime.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFrame>
#include <QHeaderView>

// 辅助：创建卡片 QFrame
static QFrame *createCard()
{
    auto *card = new QFrame;
    card->setProperty("class", "card");
    card->setStyleSheet(
        "QFrame { background-color: #1e293b; border: 1px solid #334155; border-radius: 12px; }");
    return card;
}

PageRealtime::PageRealtime(QWidget *parent)
    : QWidget(parent)
{
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 20, 24, 20);
    mainLayout->setSpacing(16);

    // 页面标题
    auto *titleLabel = new QLabel("🔍  实时监控");
    titleLabel->setObjectName("pageTitle");
    mainLayout->addWidget(titleLabel);

    // === 上半部分：刷卡信息卡片 ===
    auto *swipeCard = createCard();
    auto *swipeLayout = new QHBoxLayout(swipeCard);
    swipeLayout->setContentsMargins(24, 24, 24, 24);
    swipeLayout->setSpacing(24);

    // 左侧：头像区域
    auto *avatarFrame = new QFrame;
    avatarFrame->setFixedSize(160, 160);
    avatarFrame->setStyleSheet(
        "QFrame { background-color: #334155; border-radius: 80px; border: 3px solid #06b6d4; }");
    auto *avatarLayout = new QVBoxLayout(avatarFrame);
    m_avatarLabel = new QLabel("👤");
    m_avatarLabel->setStyleSheet("font-size: 64px; background: transparent; border: none;");
    m_avatarLabel->setAlignment(Qt::AlignCenter);
    avatarLayout->addWidget(m_avatarLabel);

    swipeLayout->addWidget(avatarFrame);

    // 右侧：信息面板
    auto *infoLayout = new QGridLayout;
    infoLayout->setSpacing(12);

    auto addInfoRow = [&](int row, const QString &title, QLabel *&valueLabel) {
        auto *titleLabel = new QLabel(title);
        titleLabel->setObjectName("subtitle");
        titleLabel->setStyleSheet("color: #94a3b8; font-size: 14px; background: transparent;");
        valueLabel = new QLabel("--");
        valueLabel->setStyleSheet("color: #f1f5f9; font-size: 20px; font-weight: bold; background: transparent;");
        infoLayout->addWidget(titleLabel, row, 0);
        infoLayout->addWidget(valueLabel, row, 1);
    };

    addInfoRow(0, "姓  名", m_nameLabel);
    addInfoRow(1, "卡  号", m_idLabel);
    addInfoRow(2, "部  门", m_deptLabel);
    addInfoRow(3, "时  间", m_timeLabel);

    // 状态标签
    auto *statusTitleLabel = new QLabel("状  态");
    statusTitleLabel->setObjectName("subtitle");
    statusTitleLabel->setStyleSheet("color: #94a3b8; font-size: 14px; background: transparent;");
    m_statusLabel = new QLabel("等待刷卡...");
    m_statusLabel->setObjectName("statusNone");
    m_statusLabel->setStyleSheet(
        "background-color: rgba(100, 116, 139, 0.15); color: #64748b; "
        "border-radius: 6px; padding: 4px 16px; font-size: 16px; font-weight: bold;");
    infoLayout->addWidget(statusTitleLabel, 4, 0);
    infoLayout->addWidget(m_statusLabel, 4, 1);

    infoLayout->setColumnStretch(1, 1);
    swipeLayout->addLayout(infoLayout, 1);

    mainLayout->addWidget(swipeCard);

    // === 下半部分：最近打卡记录 ===
    auto *recentLabel = new QLabel("📋  最近打卡记录");
    recentLabel->setObjectName("sectionTitle");
    mainLayout->addWidget(recentLabel);

    m_recentTable = new QTableWidget;
    m_recentTable->setColumnCount(5);
    m_recentTable->setHorizontalHeaderLabels({"时间", "姓名", "卡号", "部门", "状态"});
    m_recentTable->horizontalHeader()->setStretchLastSection(true);
    m_recentTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_recentTable->verticalHeader()->setVisible(false);
    m_recentTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_recentTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_recentTable->setAlternatingRowColors(true);
    m_recentTable->setShowGrid(false);
    m_recentTable->setMaximumHeight(260);
    mainLayout->addWidget(m_recentTable);

    mainLayout->addStretch();

    // 定时模拟刷卡
    m_swipeTimer = new QTimer(this);
    connect(m_swipeTimer, &QTimer::timeout, this, &PageRealtime::onSimulateSwipe);
    m_swipeTimer->start(4000);  // 每 4 秒模拟一次

    // 立即模拟一次
    onSimulateSwipe();
}

void PageRealtime::onSimulateSwipe()
{
    auto rec = MockData::instance().simulateSwipe();
    updateSwipeDisplay(rec);
    addRecentRecord(rec);
}

void PageRealtime::updateSwipeDisplay(const AttendanceRecord &rec)
{
    m_nameLabel->setText(rec.name);
    m_idLabel->setText(rec.cardId);
    m_deptLabel->setText(rec.department);
    m_timeLabel->setText(rec.dateTime.toString("HH:mm:ss"));

    if (rec.status == AttendanceRecord::Normal) {
        m_statusLabel->setText("✅ 正常打卡");
        m_statusLabel->setStyleSheet(
            "background-color: rgba(34, 197, 94, 0.15); color: #22c55e; "
            "border-radius: 6px; padding: 4px 16px; font-size: 16px; font-weight: bold;");
    } else {
        m_statusLabel->setText("⚠️ 迟到");
        m_statusLabel->setStyleSheet(
            "background-color: rgba(245, 158, 11, 0.15); color: #f59e0b; "
            "border-radius: 6px; padding: 4px 16px; font-size: 16px; font-weight: bold;");
    }
}

void PageRealtime::addRecentRecord(const AttendanceRecord &rec)
{
    int row = 0;
    m_recentTable->insertRow(row);

    auto *timeItem = new QTableWidgetItem(rec.dateTime.toString("HH:mm:ss"));
    auto *nameItem = new QTableWidgetItem(rec.name);
    auto *cardItem = new QTableWidgetItem(rec.cardId);
    auto *deptItem = new QTableWidgetItem(rec.department);
    auto *statusItem = new QTableWidgetItem(
        rec.status == AttendanceRecord::Normal ? "✅ 正常" : "⚠️ 迟到");

    timeItem->setTextAlignment(Qt::AlignCenter);
    nameItem->setTextAlignment(Qt::AlignCenter);
    cardItem->setTextAlignment(Qt::AlignCenter);
    deptItem->setTextAlignment(Qt::AlignCenter);
    statusItem->setTextAlignment(Qt::AlignCenter);

    if (rec.status == AttendanceRecord::Late)
        statusItem->setForeground(QColor("#f59e0b"));
    else
        statusItem->setForeground(QColor("#22c55e"));

    m_recentTable->setItem(row, 0, timeItem);
    m_recentTable->setItem(row, 1, nameItem);
    m_recentTable->setItem(row, 2, cardItem);
    m_recentTable->setItem(row, 3, deptItem);
    m_recentTable->setItem(row, 4, statusItem);

    // 限制最多 20 行
    while (m_recentTable->rowCount() > 20)
        m_recentTable->removeRow(m_recentTable->rowCount() - 1);
}
