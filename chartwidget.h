#ifndef CHARTWIDGET_H
#define CHARTWIDGET_H

#include <QWidget>
#include <QVector>
#include <QString>

struct BarData {
    QString label;
    double value;
};

class ChartWidget : public QWidget
{
    Q_OBJECT
public:
    explicit ChartWidget(QWidget *parent = nullptr);

    void setData(const QVector<BarData> &data);
    void setYRange(double min, double max);
    void setBarColor(const QColor &color);

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    QVector<BarData> m_data;
    double m_yMin = 0;
    double m_yMax = 100;
    QColor m_barColor = QColor(6, 182, 212);  // cyan
};

#endif // CHARTWIDGET_H
