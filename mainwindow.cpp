#include "mainwindow.h"
#include "titlebar.h"
#include "sidebar.h"
#include "pagerealtime.h"
#include "pagerecord.h"
#include "pageemployee.h"
#include "pagestats.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QMenuBar>
#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    // 无边框窗口
    setWindowFlags(Qt::FramelessWindowHint | Qt::Window);
    setMinimumSize(1100, 700);
    resize(1200, 750);

    // 去掉默认的菜单栏和状态栏
    menuBar()->hide();
    statusBar()->hide();

    // 中心部件
    auto *centralWidget = new QWidget;
    setCentralWidget(centralWidget);
    centralWidget->setObjectName("centralWidget");

    auto *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // 标题栏
    m_titleBar = new TitleBar(this);
    mainLayout->addWidget(m_titleBar);

    // 内容区（侧边栏 + 页面）
    auto *contentLayout = new QHBoxLayout;
    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(0);

    // 侧边栏
    m_sidebar = new Sidebar(this);
    contentLayout->addWidget(m_sidebar);

    // 侧边栏与内容区之间的分隔线
    auto *vSep = new QFrame;
    vSep->setObjectName("separator");
    vSep->setFrameShape(QFrame::VLine);
    vSep->setFixedWidth(1);
    contentLayout->addWidget(vSep);

    // 页面栈
    m_stackedWidget = new QStackedWidget;

    m_pageRealtime = new PageRealtime(this);
    m_pageRecord = new PageRecord(this);
    m_pageEmployee = new PageEmployee(this);
    m_pageStats = new PageStats(this);

    m_stackedWidget->addWidget(m_pageRealtime);
    m_stackedWidget->addWidget(m_pageRecord);
    m_stackedWidget->addWidget(m_pageEmployee);
    m_stackedWidget->addWidget(m_pageStats);

    contentLayout->addWidget(m_stackedWidget);

    auto *contentWidget = new QWidget;
    contentWidget->setLayout(contentLayout);
    mainLayout->addWidget(contentWidget);

    // 侧边栏切换页面
    connect(m_sidebar, &Sidebar::pageChanged, m_stackedWidget, &QStackedWidget::setCurrentIndex);
}

MainWindow::~MainWindow()
{
}
