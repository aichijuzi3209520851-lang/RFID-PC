#include "chartwidget.h"
#include <QPainter>

ChartWidget::ChartWidget(QWidget *parent)
    : QWidget(parent)
{
    setMinimumHeight(200);
}

void ChartWidget::setData(const QVector<BarData> &data)
{
    m_data = data;
    update();
}

void ChartWidget::setYRange(double min, double max)
{
    m_yMin = min;
    m_yMax = max;
    update();
}

void ChartWidget::setBarColor(const QColor &color)
{
    m_barColor = color;
    update();
}

void ChartWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    const int barCount = m_data.size();
    if (barCount == 0)
        return;

    const int leftMargin = 50;
    const int rightMargin = 20;
    const int topMargin = 20;
    const int bottomMargin = 40;

    QRect chartRect(leftMargin, topMargin,
                    width() - leftMargin - rightMargin,
                    height() - topMargin - bottomMargin);

    // 网格线和 Y 轴标签
    p.setPen(QPen(QColor("#334155"), 1));
    p.setFont(QFont("Microsoft YaHei", 9));
    const int gridLines = 5;
    for (int i = 0; i <= gridLines; ++i) {
        int y = chartRect.top() + i * chartRect.height() / gridLines;
        p.drawLine(chartRect.left(), y, chartRect.right(), y);

        double val = m_yMax - i * (m_yMax - m_yMin) / gridLines;
        p.setPen(QColor("#94a3b8"));
        p.drawText(QRect(0, y - 10, leftMargin - 8, 20),
                   Qt::AlignRight | Qt::AlignVCenter,
                   QString::number(val, 'f', 0));
        p.setPen(QPen(QColor("#334155"), 1));
    }

    // 柱状图
    double barWidth = chartRect.width() / (barCount * 2.0);
    if (barWidth < 8) barWidth = 8;

    for (int i = 0; i < barCount; ++i) {
        double x = chartRect.left() + (i * 2 + 0.5) * barWidth;
        double ratio = (m_data[i].value - m_yMin) / (m_yMax - m_yMin);
        if (ratio < 0) ratio = 0;
        if (ratio > 1) ratio = 1;
        double barH = ratio * chartRect.height();
        double y = chartRect.bottom() - barH;

        // 柱子渐变
        QLinearGradient grad(x, y, x, chartRect.bottom());
        grad.setColorAt(0, m_barColor.lighter(130));
        grad.setColorAt(1, m_barColor);
        p.setBrush(grad);
        p.setPen(Qt::NoPen);

        // 圆角矩形柱子
        p.drawRoundedRect(QRectF(x, y, barWidth, barH).toRect(), 4, 4);

        // 数值标签
        p.setPen(QColor("#e2e8f0"));
        p.setFont(QFont("Microsoft YaHei", 9, QFont::Bold));
        p.drawText(QRectF(x - 10, y - 20, barWidth + 20, 18),
                   Qt::AlignCenter,
                   QString::number(m_data[i].value, 'f', 0));

        // X 轴标签
        p.setPen(QColor("#94a3b8"));
        p.setFont(QFont("Microsoft YaHei", 9));
        p.drawText(QRectF(x - 20, chartRect.bottom() + 4, barWidth + 40, 24),
                   Qt::AlignCenter,
                   m_data[i].label);
    }
}
