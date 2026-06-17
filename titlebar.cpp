#include "titlebar.h"
#include <QMouseEvent>
#include <QDateTime>
#include <QApplication>

TitleBar::TitleBar(QWidget *parent)
    : QWidget(parent)
    , m_moving(false)
{
    setFixedHeight(48);
    setAttribute(Qt::WA_StyledBackground);

    m_iconLabel = new QLabel("📡");
    m_iconLabel->setObjectName("subtitle");
    m_iconLabel->setStyleSheet("font-size: 18px; padding: 0 4px;");

    m_titleLabel = new QLabel("RFID 考勤系统");
    m_titleLabel->setObjectName("titleLabel");

    m_clockLabel = new QLabel;
    m_clockLabel->setObjectName("clockLabel");
    m_clockLabel->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

    m_minBtn = new QPushButton("—");
    m_maxBtn = new QPushButton("□");
    m_closeBtn = new QPushButton("✕");
    m_closeBtn->setObjectName("closeBtn");

    connect(m_minBtn, &QPushButton::clicked, this, []() {
        if (auto w = qobject_cast<QWidget*>(QApplication::activeWindow()))
            w->showMinimized();
    });
    connect(m_maxBtn, &QPushButton::clicked, this, [this]() {
        if (auto w = qobject_cast<QWidget*>(QApplication::activeWindow())) {
            if (w->isMaximized()) {
                w->showNormal();
                m_maxBtn->setText("□");
            } else {
                w->showMaximized();
                m_maxBtn->setText("❐");
            }
        }
    });
    connect(m_closeBtn, &QPushButton::clicked, this, []() {
        if (auto w = qobject_cast<QWidget*>(QApplication::activeWindow()))
            w->close();
    });

    auto *layout = new QHBoxLayout(this);
    layout->setContentsMargins(12, 0, 8, 0);
    layout->setSpacing(8);
    layout->addWidget(m_iconLabel);
    layout->addWidget(m_titleLabel);
    layout->addStretch();
    layout->addWidget(m_clockLabel);
    layout->addSpacing(12);
    layout->addWidget(m_minBtn);
    layout->addWidget(m_maxBtn);
    layout->addWidget(m_closeBtn);

    // 实时时钟
    m_clockTimer = new QTimer(this);
    connect(m_clockTimer, &QTimer::timeout, this, &TitleBar::onUpdateClock);
    m_clockTimer->start(1000);
    onUpdateClock();
}

void TitleBar::onUpdateClock()
{
    m_clockLabel->setText(QDateTime::currentDateTime().toString("yyyy-MM-dd  HH:mm:ss"));
}

void TitleBar::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_moving = true;
        m_dragPos = event->globalPos() - window()->pos();
    }
}

void TitleBar::mouseMoveEvent(QMouseEvent *event)
{
    if (m_moving && (event->buttons() & Qt::LeftButton)) {
        window()->move(event->globalPos() - m_dragPos);
    }
}

void TitleBar::mouseReleaseEvent(QMouseEvent *event)
{
    Q_UNUSED(event);
    m_moving = false;
}
