#ifndef PAGEREALTIME_H
#define PAGEREALTIME_H

#include <QWidget>
#include <QLabel>
#include <QTableWidget>
#include <QTimer>
#include "mockdata.h"

class PageRealtime : public QWidget
{
    Q_OBJECT
public:
    explicit PageRealtime(QWidget *parent = nullptr);

private slots:
    void onSimulateSwipe();

private:
    QLabel *m_avatarLabel;
    QLabel *m_nameLabel;
    QLabel *m_idLabel;
    QLabel *m_deptLabel;
    QLabel *m_timeLabel;
    QLabel *m_statusLabel;
    QTableWidget *m_recentTable;
    QTimer *m_swipeTimer;

    void updateSwipeDisplay(const AttendanceRecord &rec);
    void addRecentRecord(const AttendanceRecord &rec);
};

#endif // PAGEREALTIME_H
