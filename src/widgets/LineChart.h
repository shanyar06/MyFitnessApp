#pragma once
#include <QWidget>
#include <QVector>

class LineChart : public QWidget {
    Q_OBJECT
public:
    explicit LineChart(QWidget* parent = nullptr);

    void setSeries(const QVector<double>& y);
    void setTitle(const QString& t);

protected:
    void paintEvent(QPaintEvent* e) override;

private:
    QVector<double> series_;
    QString title_;
};
