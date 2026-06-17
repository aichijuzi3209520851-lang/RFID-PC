#ifndef PAGESTATS_H
#define PAGESTATS_H

#include <QWidget>
#include <QLabel>
#include <QTableWidget>
#include "chartwidget.h"

class PageStats : public QWidget
{
    Q_OBJECT
public:
    explicit PageStats(QWidget *parent = nullptr);

private:
    void updateStats();

    QLabel *m_totalLabel;
    QLabel *m_todayLabel;
    QLabel *m_lateLabel;
    QLabel *m_rateLabel;
    ChartWidget *m_chart;
    QTableWidget *m_alertTable;
};

#endif // PAGESTATS_H
