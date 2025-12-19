#ifndef CHARTWIDGET_H
#define CHARTWIDGET_H

#include <QWidget>
#include <QPainter>
#include <QVector>
#include <QPair>
#include "statistics.h"

class ChartWidget : public QWidget
{
    Q_OBJECT

public:
    explicit ChartWidget(QWidget *parent = nullptr);

    void setStatistics(Statistics* stats);
    void drawChart();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    Statistics* m_statistics;
    QVector<QPair<int, int>> m_humanData;
    QVector<QPair<int, int>> m_zombieData;

    void drawGrid(QPainter &painter);
    void drawAxes(QPainter &painter);
    void drawCurves(QPainter &painter);
    void drawLegend(QPainter &painter);

    QPointF dataToPoint(int time, int population) const;
};

#endif // CHARTWIDGET_H
