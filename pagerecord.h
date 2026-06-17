#ifndef PAGERECORD_H
#define PAGERECORD_H

#include <QWidget>
#include <QLineEdit>
#include <QDateEdit>
#include <QTableWidget>
#include <QPushButton>
#include <QLabel>
#include <QComboBox>

class PageRecord : public QWidget
{
    Q_OBJECT
public:
    explicit PageRecord(QWidget *parent = nullptr);

private slots:
    void onSearch();
    void onPrevPage();
    void onNextPage();

private:
    void loadPage();
    void applyFilters();

    QDateEdit *m_dateFrom;
    QDateEdit *m_dateTo;
    QLineEdit *m_searchEdit;
    QComboBox *m_deptCombo;
    QTableWidget *m_table;
    QLabel *m_pageLabel;
    QPushButton *m_prevBtn;
    QPushButton *m_nextBtn;

    struct RecordRow {
        QString time, name, cardId, dept, status;
    };
    QVector<RecordRow> m_filtered;
    int m_currentPage = 0;
    int m_pageSize = 15;
};

#endif // PAGERECORD_H
