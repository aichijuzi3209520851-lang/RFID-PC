#include "sidebar.h"
#include <QFrame>

Sidebar::Sidebar(QWidget *parent)
    : QWidget(parent)
{
    setFixedWidth(220);
    setAttribute(Qt::WA_StyledBackground);

    auto *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 12);
    layout->setSpacing(0);

    // Logo
    auto *logoBtn = new QPushButton("📡  RFID 考勤系统");
    logoBtn->setObjectName("logoBtn");
    logoBtn->setEnabled(false);
    layout->addWidget(logoBtn);

    // 分隔线
    auto *sep1 = new QFrame;
    sep1->setObjectName("separator");
    sep1->setFrameShape(QFrame::HLine);
    sep1->setFixedHeight(1);
    layout->addWidget(sep1);
    layout->addSpacing(12);

    // 导航按钮
    m_btnGroup = new QButtonGroup(this);
    m_btnGroup->setExclusive(true);

    struct NavItem {
        QString icon;
        QString text;
    };
    NavItem items[] = {
        {"🔍", "  实时监控"},
        {"📋", "  打卡记录"},
        {"👤", "  人员管理"},
        {"📊", "  数据统计"},
    };

    for (int i = 0; i < 4; ++i) {
        auto *btn = createNavButton(items[i].icon, items[i].text);
        btn->setCheckable(true);
        m_btnGroup->addButton(btn, i);
        layout->addWidget(btn);
    }

    // 底部弹性空间
    layout->addStretch();

    // 底部分隔线
    auto *sep2 = new QFrame;
    sep2->setObjectName("separator");
    sep2->setFrameShape(QFrame::HLine);
    sep2->setFixedHeight(1);
    layout->addWidget(sep2);

    // 设置按钮
    auto *settingsBtn = createNavButton("⚙", "  设置");
    settingsBtn->setEnabled(false);
    layout->addWidget(settingsBtn);

    // 默认选中第一个
    m_btnGroup->button(0)->setChecked(true);

    connect(m_btnGroup, QOverload<int>::of(&QButtonGroup::idClicked),
            this, &Sidebar::pageChanged);
}

QPushButton *Sidebar::createNavButton(const QString &icon, const QString &text)
{
    auto *btn = new QPushButton(icon + text);
    btn->setCursor(Qt::PointingHandCursor);
    btn->setMinimumHeight(44);
    return btn;
}
