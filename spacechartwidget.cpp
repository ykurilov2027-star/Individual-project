#include "spacechartwidget.h"
#include <QPainter>
#include <QtMath>

SpaceChartWidget::SpaceChartWidget(const SweeperEngine* engine, QWidget* parent)
    : QWidget(parent), m_engine(engine) {
    setMinimumHeight(350);
}

void SpaceChartWidget::paintEvent(QPaintEvent* event) {
    Q_UNUSED(event);
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), QColor(30, 30, 35));

    const auto& items = m_engine->currentItems();
    qint64 total = m_engine->totalSize();
    if (items.isEmpty() || total == 0) return;

    int side = qMin(width() - 150, height()) - 40;
    QRectF chartRect(20, height() / 2.0 - side / 2.0, side, side);

    int startAngle = 90 * 16;
    double threshold = 0.05;
    double otherRatio = 0.0;

    int count = 0;
    for (const auto& item : items) {
        if ((double)item.size / total >= threshold) count++;
    }

    int colorIdx = 0;
    for (const auto& item : items) {
        double ratio = (double)item.size / total;
        if (ratio < threshold) {
            otherRatio += ratio;
            continue;
        }

        QColor color = QColor::fromHsv((colorIdx * 360 / (count + 1)), 180, 220);
        int spanAngle = (int)(ratio * 360.0 * 16.0);

        painter.setBrush(color);
        painter.setPen(QPen(QColor(30, 30, 35), 2));
        painter.drawPie(chartRect, startAngle, spanAngle);

        painter.setBrush(color);
        painter.drawRect(chartRect.right() + 20, chartRect.top() + (colorIdx * 30) + 10, 15, 15);

        painter.setPen(Qt::white);
        QString label = QString("%1 (%2%)").arg(item.name).arg(ratio * 100, 0, 'f', 1);
        painter.drawText(chartRect.right() + 45, chartRect.top() + (colorIdx * 30) + 22, label);

        startAngle += spanAngle;
        colorIdx++;
    }

    if (otherRatio > 0) {
        int otherSpan = (int)(otherRatio * 360.0 * 16.0);
        painter.setBrush(QColor(100, 100, 100));
        painter.setPen(QPen(QColor(30, 30, 35), 2));
        painter.drawPie(chartRect, startAngle, otherSpan);

        painter.setBrush(QColor(100, 100, 100));
        painter.drawRect(chartRect.right() + 20, chartRect.top() + (colorIdx * 30) + 10, 15, 15);

        painter.setPen(Qt::white);
        painter.drawText(chartRect.right() + 45, chartRect.top() + (colorIdx * 30) + 22, "Інше");
    }

    painter.setBrush(QColor(30, 30, 35));
    painter.setPen(Qt::NoPen);
    painter.drawEllipse(chartRect.center(), side * 0.25, side * 0.25);
}
