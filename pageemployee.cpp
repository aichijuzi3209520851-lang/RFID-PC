#include "pageemployee.h"
#include "cameradialog.h"
#include "mockdata.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QFrame>
#include <QHeaderView>
#include <QMessageBox>

PageEmployee::PageEmployee(QWidget *parent)
    : QWidget(parent)
{
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 20, 24, 20);
    mainLayout->setSpacing(16);

    // 标题
    auto *titleLabel = new QLabel("👤  人员管理");
    titleLabel->setObjectName("pageTitle");
    mainLayout->addWidget(titleLabel);

    // 搜索栏
    auto *searchLayout = new QHBoxLayout;
    searchLayout->setSpacing(12);
    m_searchEdit = new QLineEdit;
    m_searchEdit->setPlaceholderText("搜索姓名、工号或卡号...");
    m_searchEdit->setFixedWidth(300);
    searchLayout->addWidget(m_searchEdit);

    auto *searchBtn = new QPushButton("🔍 搜索");
    searchBtn->setObjectName("primaryBtn");
    searchLayout->addWidget(searchBtn);
    searchLayout->addStretch();

    auto *addBtn = new QPushButton("➕ 添加员工");
    addBtn->setObjectName("successBtn");
    searchLayout->addWidget(addBtn);
    mainLayout->addLayout(searchLayout);

    // 主内容区：左侧列表 + 右侧编辑面板
    auto *contentLayout = new QHBoxLayout;
    contentLayout->setSpacing(16);

    // 左侧：员工列表
    auto *listCard = new QFrame;
    listCard->setStyleSheet(
        "QFrame { background-color: #1e293b; border: 1px solid #334155; border-radius: 12px; }");
    auto *listLayout = new QVBoxLayout(listCard);
    listLayout->setContentsMargins(8, 8, 8, 8);

    m_table = new QTableWidget;
    m_table->setColumnCount(4);
    m_table->setHorizontalHeaderLabels({"姓名", "工号", "部门", "卡号"});
    m_table->horizontalHeader()->setStretchLastSection(true);
    m_table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    m_table->verticalHeader()->setVisible(false);
    m_table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    m_table->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_table->setAlternatingRowColors(true);
    m_table->setShowGrid(false);
    listLayout->addWidget(m_table);

    contentLayout->addWidget(listCard, 3);

    // 右侧：编辑面板
    auto *editCard = new QFrame;
    editCard->setStyleSheet(
        "QFrame { background-color: #1e293b; border: 1px solid #334155; border-radius: 12px; }");
    editCard->setFixedWidth(320);
    auto *editLayout = new QVBoxLayout(editCard);
    editLayout->setContentsMargins(20, 20, 20, 20);
    editLayout->setSpacing(16);

    auto *editTitle = new QLabel("📝 员工信息");
    editTitle->setObjectName("sectionTitle");
    editLayout->addWidget(editTitle);

    // 头像 + 拍照按钮
    auto *avatarLayout = new QVBoxLayout;
    avatarLayout->setSpacing(10);
    avatarLayout->setAlignment(Qt::AlignHCenter);

    auto *avatarFrame = new QFrame;
    avatarFrame->setFixedSize(80, 80);
    avatarFrame->setStyleSheet(
        "QFrame { background-color: #334155; border-radius: 40px; border: 2px solid #06b6d4; }");
    auto *avatarInnerLayout = new QVBoxLayout(avatarFrame);
    m_avatarLabel = new QLabel("👤");
    m_avatarLabel->setStyleSheet("font-size: 32px; background: transparent; border: none;");
    m_avatarLabel->setAlignment(Qt::AlignCenter);
    avatarInnerLayout->addWidget(m_avatarLabel);
    avatarLayout->addWidget(avatarFrame, 0, Qt::AlignHCenter);

    auto *photoBtn = new QPushButton("📷 拍摄头像");
    photoBtn->setObjectName("primaryBtn");
    photoBtn->setFixedWidth(120);
    photoBtn->setFixedHeight(30);
    avatarLayout->addWidget(photoBtn, 0, Qt::AlignHCenter);

    editLayout->addLayout(avatarLayout);

    // 表单字段 — 限宽居中
    auto *formWidget = new QWidget;
    auto *formLayout = new QFormLayout(formWidget);
    formLayout->setContentsMargins(10, 0, 10, 0);
    formLayout->setSpacing(10);
    formLayout->setHorizontalSpacing(12);

    auto addField = [&](const QString &label, QWidget *widget, int width) {
        widget->setFixedWidth(width);
        formLayout->addRow(label, widget);
    };

    m_nameEdit = new QLineEdit;
    m_nameEdit->setPlaceholderText("输入姓名");
    addField("姓名", m_nameEdit, 240);

    m_idEdit = new QLineEdit;
    m_idEdit->setPlaceholderText("如 2024001");
    addField("工号", m_idEdit, 240);

    m_deptCombo = new QComboBox;
    m_deptCombo->addItems({"技术部", "市场部", "财务部", "人事部", "运营部"});
    addField("部门", m_deptCombo, 240);

    m_cardLabel = new QLabel("未绑定");
    m_cardLabel->setStyleSheet(
        "color: #64748b; font-size: 14px; background: #0f172a; "
        "border: 1px solid #334155; border-radius: 8px; padding: 8px 12px;");
    addField("RFID 卡号", m_cardLabel, 240);

    editLayout->addWidget(formWidget);

    // 按钮区
    m_bindBtn = new QPushButton("🔗 模拟绑卡");
    m_bindBtn->setObjectName("primaryBtn");
    m_bindBtn->setFixedWidth(130);
    editLayout->addWidget(m_bindBtn, 0, Qt::AlignHCenter);

    auto *btnLayout = new QHBoxLayout;
    btnLayout->setSpacing(10);
    btnLayout->setAlignment(Qt::AlignHCenter);
    m_saveBtn = new QPushButton("💾 保存");
    m_saveBtn->setObjectName("successBtn");
    m_saveBtn->setFixedWidth(100);
    m_delBtn = new QPushButton("🗑 删除");
    m_delBtn->setObjectName("dangerBtn");
    m_delBtn->setFixedWidth(100);
    btnLayout->addWidget(m_saveBtn);
    btnLayout->addWidget(m_delBtn);
    editLayout->addLayout(btnLayout);

    editLayout->addStretch();
    contentLayout->addWidget(editCard, 2);

    mainLayout->addLayout(contentLayout, 1);

    // 信号连接
    connect(searchBtn, &QPushButton::clicked, this, &PageEmployee::onSearch);
    connect(addBtn, &QPushButton::clicked, this, &PageEmployee::onAdd);
    connect(m_saveBtn, &QPushButton::clicked, this, &PageEmployee::onSave);
    connect(m_delBtn, &QPushButton::clicked, this, &PageEmployee::onDelete);
    connect(m_bindBtn, &QPushButton::clicked, this, &PageEmployee::onBindCard);
    connect(photoBtn, &QPushButton::clicked, this, &PageEmployee::onCapturePhoto);
    connect(m_table, &QTableWidget::cellClicked, this, &PageEmployee::onTableSelect);

    loadTable();
}

void PageEmployee::loadTable()
{
    const auto &emps = MockData::instance().employees();
    m_table->setRowCount(emps.size());

    for (int i = 0; i < emps.size(); ++i) {
        const auto &e = emps[i];
        auto *nameItem = new QTableWidgetItem(e.name);
        auto *idItem = new QTableWidgetItem(QString::number(e.id));
        auto *deptItem = new QTableWidgetItem(e.department);
        auto *cardItem = new QTableWidgetItem(e.cardId);

        nameItem->setTextAlignment(Qt::AlignCenter);
        idItem->setTextAlignment(Qt::AlignCenter);
        deptItem->setTextAlignment(Qt::AlignCenter);
        cardItem->setTextAlignment(Qt::AlignCenter);

        m_table->setItem(i, 0, nameItem);
        m_table->setItem(i, 1, idItem);
        m_table->setItem(i, 2, deptItem);
        m_table->setItem(i, 3, cardItem);
    }
}

void PageEmployee::onSearch()
{
    QString keyword = m_searchEdit->text().trimmed().toLower();
    for (int i = 0; i < m_table->rowCount(); ++i) {
        bool match = keyword.isEmpty();
        if (!match) {
            for (int col = 0; col < m_table->columnCount(); ++col) {
                auto *item = m_table->item(i, col);
                if (item && item->text().toLower().contains(keyword)) {
                    match = true;
                    break;
                }
            }
        }
        m_table->setRowHidden(i, !match);
    }
}

void PageEmployee::onTableSelect()
{
    int row = m_table->currentRow();
    if (row < 0) return;
    m_selectedRow = row;

    m_nameEdit->setText(m_table->item(row, 0)->text());
    m_idEdit->setText(m_table->item(row, 1)->text());

    QString dept = m_table->item(row, 2)->text();
    int idx = m_deptCombo->findText(dept);
    if (idx >= 0) m_deptCombo->setCurrentIndex(idx);

    QString card = m_table->item(row, 3)->text();
    m_cardLabel->setText(card);
    m_cardLabel->setStyleSheet(
        "color: #06b6d4; font-size: 14px; font-weight: bold; "
        "background: #0f172a; border: 1px solid #334155; border-radius: 8px; padding: 8px 12px;");
}

void PageEmployee::onAdd()
{
    clearForm();
    m_nameEdit->setFocus();
    m_selectedRow = -1;
}

void PageEmployee::onDelete()
{
    if (m_selectedRow < 0) return;
    int ret = QMessageBox::question(this, "确认删除",
        QString("确定要删除员工 \"%1\" 吗？").arg(m_table->item(m_selectedRow, 0)->text()),
        QMessageBox::Yes | QMessageBox::No);
    if (ret == QMessageBox::Yes) {
        m_table->removeRow(m_selectedRow);
        m_selectedRow = -1;
        clearForm();
    }
}

void PageEmployee::onSave()
{
    QString name = m_nameEdit->text().trimmed();
    QString id = m_idEdit->text().trimmed();
    if (name.isEmpty() || id.isEmpty()) {
        QMessageBox::warning(this, "提示", "姓名和工号不能为空");
        return;
    }

    if (m_selectedRow >= 0) {
        // 更新已有行
        m_table->item(m_selectedRow, 0)->setText(name);
        m_table->item(m_selectedRow, 1)->setText(id);
        m_table->item(m_selectedRow, 2)->setText(m_deptCombo->currentText());
    } else {
        // 添加新行
        int row = m_table->rowCount();
        m_table->insertRow(row);
        auto *nameItem = new QTableWidgetItem(name);
        auto *idItem = new QTableWidgetItem(id);
        auto *deptItem = new QTableWidgetItem(m_deptCombo->currentText());
        auto *cardItem = new QTableWidgetItem(m_cardLabel->text());

        nameItem->setTextAlignment(Qt::AlignCenter);
        idItem->setTextAlignment(Qt::AlignCenter);
        deptItem->setTextAlignment(Qt::AlignCenter);
        cardItem->setTextAlignment(Qt::AlignCenter);

        m_table->setItem(row, 0, nameItem);
        m_table->setItem(row, 1, idItem);
        m_table->setItem(row, 2, deptItem);
        m_table->setItem(row, 3, cardItem);
    }
}

void PageEmployee::onBindCard()
{
    // 模拟绑卡：生成一个随机卡号
    static int cardCounter = 0xB0000001;
    QString cardId = QString("%1").arg(cardCounter++, 8, 16, QChar('0')).toUpper();
    m_cardLabel->setText(cardId);
    m_cardLabel->setStyleSheet(
        "color: #06b6d4; font-size: 14px; font-weight: bold; "
        "background: #0f172a; border: 1px solid #334155; border-radius: 8px; padding: 8px 12px;");

    // 同步更新表格
    if (m_selectedRow >= 0) {
        m_table->item(m_selectedRow, 3)->setText(cardId);
    }
}

void PageEmployee::onCapturePhoto()
{
    CameraDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        m_avatarPixmap = dlg.capturedPixmap();
        // 缩放到头像框大小并裁剪为圆形
        QPixmap scaled = m_avatarPixmap.scaled(96, 96, Qt::KeepAspectRatioByExpanding,
                                                Qt::SmoothTransformation);
        // 裁剪为正方形
        int side = qMin(scaled.width(), scaled.height());
        QPixmap cropped = scaled.copy((scaled.width() - side) / 2,
                                       (scaled.height() - side) / 2, side, side);
        m_avatarLabel->setPixmap(cropped);
        m_avatarLabel->setStyleSheet(
            "background: transparent; border: none; border-radius: 48px; padding: 4px;");
    }
}

void PageEmployee::clearForm()
{
    m_nameEdit->clear();
    m_idEdit->clear();
    m_deptCombo->setCurrentIndex(0);
    m_cardLabel->setText("未绑定");
    m_cardLabel->setStyleSheet(
        "color: #64748b; font-size: 14px; background: #0f172a; "
        "border: 1px solid #334155; border-radius: 8px; padding: 8px 12px;");
    // 重置头像
    m_avatarLabel->setText("👤");
    m_avatarLabel->setStyleSheet("font-size: 32px; background: transparent; border: none;");
    m_avatarPixmap = QPixmap();
}
