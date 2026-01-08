#include "LineChart.h"

#include <QPainter>
#include <QPainterPath>
#include <algorithm>

LineChart::LineChart(QWidget* parent) : QWidget(parent) {
    setMinimumHeight(170);
}

void LineChart::setSeries(const QVector<double>& y) {
    series_ = y;
    update();
}

void LineChart::setTitle(const QString& t) {
    title_ = t;
    update();
}

void LineChart::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    //card background
    QRect r = rect().adjusted(0, 0, -1, -1);
    p.setPen(QColor("#273244"));
    p.setBrush(QColor("#0f141c"));
    p.drawRoundedRect(r, 12, 12);

    //title
    p.setPen(QColor("#ff6a00"));
    QFont f = p.font();
    f.setPointSize(11);
    f.setBold(true);
    p.setFont(f);
    p.drawText(r.adjusted(14, 10, -14, -10), title_);

    QRect plot = r.adjusted(14, 34, -14, -14);
    p.setPen(QColor("#1b2433"));
    p.setBrush(Qt::NoBrush);
    p.drawRoundedRect(plot, 10, 10);

    if (series_.size() < 2) {
        p.setPen(QColor("#9aa4ad"));
        p.setFont(QFont(p.font().family(), 10));
        p.drawText(plot, Qt::AlignCenter, "No data (prototype)");
        return;
    }

    double minY = *std::min_element(series_.begin(), series_.end());
    double maxY = *std::max_element(series_.begin(), series_.end());
    if (maxY - minY < 1e-9) maxY = minY + 1.0;

    //grid
    p.setPen(QColor("#141b24"));
    for (int i = 1; i <= 3; i++) {
        int y = plot.top() + (plot.height() * i) / 4;
        p.drawLine(plot.left(), y, plot.right(), y);
    }

    //line path
    QPainterPath path;
    for (int i = 0; i < series_.size(); i++) {
        double t = (double)i / (series_.size() - 1);
        double yNorm = (series_[i] - minY) / (maxY - minY);

        int x = plot.left() + (int)(t * plot.width());
        int y = plot.bottom() - (int)(yNorm * plot.height());

        if (i == 0) path.moveTo(x, y);
        else path.lineTo(x, y);
    }

    p.setPen(QPen(QColor("#ff6a00"), 2.5));
    p.drawPath(path);
}
