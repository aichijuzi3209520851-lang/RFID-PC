#include "pagesettings.h"

#include "mockdata.h"

#include <QFrame>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>

PageSettings::PageSettings(QWidget *parent)
    : QWidget(parent)
{
    auto *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(24, 20, 24, 20);
    mainLayout->setSpacing(16);

    auto *titleLabel = new QLabel(QString::fromUtf8("系统设置"));
    titleLabel->setObjectName("pageTitle");
    mainLayout->addWidget(titleLabel);

    auto *timeCard = new QFrame;
    timeCard->setStyleSheet(
        "QFrame { background-color: #1e293b; border: 1px solid #334155; border-radius: 8px; }");
    auto *timeLayout = new QFormLayout(timeCard);
    timeLayout->setContentsMargins(24, 20, 24, 20);
    timeLayout->setSpacing(12);

    m_startTimeEdit = new QTimeEdit(MockData::instance().workStartTime());
    m_startTimeEdit->setDisplayFormat("HH:mm");
    m_startTimeEdit->setFixedWidth(120);
    timeLayout->addRow(QString::fromUtf8("上班时间"), m_startTimeEdit);

    m_endTimeEdit = new QTimeEdit(MockData::instance().workEndTime());
    m_endTimeEdit->setDisplayFormat("HH:mm");
    m_endTimeEdit->setFixedWidth(120);
    timeLayout->addRow(QString::fromUtf8("下班时间"), m_endTimeEdit);

    auto *saveTimeBtn = new QPushButton(QString::fromUtf8("保存时间设置"));
    saveTimeBtn->setObjectName("primaryBtn");
    saveTimeBtn->setFixedWidth(160);
    timeLayout->addRow(QString(), saveTimeBtn);
    mainLayout->addWidget(timeCard);

    auto *infoCard = new QFrame;
    infoCard->setStyleSheet(
        "QFrame { background-color: #1e293b; border: 1px solid #334155; border-radius: 8px; }");
    auto *infoLayout = new QFormLayout(infoCard);
    infoLayout->setContentsMargins(24, 20, 24, 20);
    infoLayout->setSpacing(12);

    m_statusLabel = new QLabel(QString::fromUtf8("ThingsCloud 连接由 STM32 + ESP8266 负责"));
    m_statusLabel->setStyleSheet("color: #94a3b8; background: transparent; border: none;");
    infoLayout->addRow(QString::fromUtf8("上传方式"), m_statusLabel);
    mainLayout->addWidget(infoCard);

    mainLayout->addStretch();

    connect(saveTimeBtn, &QPushButton::clicked, this, &PageSettings::onSaveTime);
}

void PageSettings::refreshSettings()
{
    m_startTimeEdit->setTime(MockData::instance().workStartTime());
    m_endTimeEdit->setTime(MockData::instance().workEndTime());
}

void PageSettings::onSaveTime()
{
    MockData::instance().setWorkStartTime(m_startTimeEdit->time());
    MockData::instance().setWorkEndTime(m_endTimeEdit->time());
    m_statusLabel->setText(QString::fromUtf8("时间设置已保存"));
    m_statusLabel->setStyleSheet("color: #22c55e; background: transparent; border: none;");
    emit settingsChanged();
}
