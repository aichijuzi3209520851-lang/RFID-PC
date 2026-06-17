#ifndef PAGESETTINGS_H
#define PAGESETTINGS_H

#include <QLabel>
#include <QTimeEdit>
#include <QWidget>

class PageSettings : public QWidget
{
    Q_OBJECT

public:
    explicit PageSettings(QWidget *parent = nullptr);

public slots:
    void refreshSettings();

signals:
    void settingsChanged();

private slots:
    void onSaveTime();

private:
    QTimeEdit *m_startTimeEdit;
    QTimeEdit *m_endTimeEdit;
    QLabel *m_statusLabel;
};

#endif // PAGESETTINGS_H
