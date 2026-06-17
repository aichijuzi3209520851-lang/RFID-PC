#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QStackedWidget>

class TitleBar;
class Sidebar;
class PageRealtime;
class PageRecord;
class PageEmployee;
class PageStats;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private:
    TitleBar *m_titleBar;
    Sidebar *m_sidebar;
    QStackedWidget *m_stackedWidget;

    PageRealtime *m_pageRealtime;
    PageRecord *m_pageRecord;
    PageEmployee *m_pageEmployee;
    PageStats *m_pageStats;
};

#endif // MAINWINDOW_H
