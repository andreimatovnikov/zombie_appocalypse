#include "chartwidget.h"
#include <QDebug>
#include <algorithm>

ChartWidget::ChartWidget(QWidget *parent)
    : QWidget(parent), m_statistics(nullptr)
{
    setMinimumSize(600, 400);
}

void ChartWidget::setStatistics(Statistics* stats)
{
    m_statistics = stats;
    if (m_statistics) {
        m_humanData = m_statistics->getHumanData();
        m_zombieData = m_statistics->getZombieData();
    }
    update();
}

void ChartWidget::drawChart()
{
    update();
}

void ChartWidget::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    if (!m_statistics || m_humanData.isEmpty()) {
        QPainter painter(this);
        painter.fillRect(rect(), Qt::white);
        painter.setPen(Qt::black);
        painter.drawText(rect(), Qt::AlignCenter, "Нет данных для графика");
        return;
    }

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Фон
    painter.fillRect(rect(), Qt::white);

    // Рисуем компоненты графика
    drawGrid(painter);
    drawAxes(painter);
    drawCurves(painter);
    drawLegend(painter);

    // Заголовок
    painter.setPen(Qt::black);
    painter.setFont(QFont("Arial", 14, QFont::Bold));
    painter.drawText(rect().adjusted(10, 10, -10, -10),
                     Qt::AlignTop | Qt::AlignHCenter,
                     "Динамика популяций");

    // Статистика
    QString stats = m_statistics->getSummary();
    painter.setFont(QFont("Arial", 10));
    painter.drawText(rect().adjusted(10, 40, -10, -10),
                     Qt::AlignTop | Qt::AlignLeft,
                     stats);
}

void ChartWidget::drawGrid(QPainter &painter)
{
    painter.setPen(QPen(QColor(230, 230, 230), 1));

    int left = 80;
    int top = 80;
    int right = width() - 40;
    int bottom = height() - 80;
    int chartWidth = right - left;
    int chartHeight = bottom - top;

    // Вертикальные линии (время)
    for (int i = 0; i <= 10; i++) {
        int x = left + (i * chartWidth) / 10;
        painter.drawLine(x, top, x, bottom);
    }

    // Горизонтальные линии (количество)
    for (int i = 0; i <= 10; i++) {
        int y = bottom - (i * chartHeight) / 10;
        painter.drawLine(left, y, right, y);
    }
}

void ChartWidget::drawAxes(QPainter &painter)
{
    painter.setPen(QPen(Qt::black, 2));

    int left = 80;
    int top = 80;
    int right = width() - 40;
    int bottom = height() - 80;

    // Оси
    painter.drawLine(left, top, left, bottom);    // Y ось
    painter.drawLine(left, bottom, right, bottom); // X ось

    // Стрелки
    painter.drawLine(left, top, left - 5, top + 10);
    painter.drawLine(left, top, left + 5, top + 10);
    painter.drawLine(right, bottom, right - 10, bottom - 5);
    painter.drawLine(right, bottom, right - 10, bottom + 5);

    // Подписи осей
    painter.setFont(QFont("Arial", 10));

    // Ось X - время
    painter.drawText(right + 10, bottom, "Время (сек)");

    int maxTime = m_statistics->getMaxTime();
    for (int i = 0; i <= 10; i++) {
        int x = left + (i * (right - left)) / 10;
        float time = (maxTime * i) / 10000.0f;  // В секундах
        QString label = QString::number(time, 'f', 1);
        painter.drawText(x - 10, bottom + 20, label);
    }

    // Ось Y - количество
    painter.save();
    painter.translate(left - 40, (top + bottom) / 2);
    painter.rotate(-90);
    painter.drawText(0, 0, "Количество агентов");
    painter.restore();

    int maxPop = m_statistics->getMaxPopulation();
    for (int i = 0; i <= 10; i++) {
        int y = bottom - (i * (bottom - top)) / 10;
        int value = (maxPop * i) / 10;
        QString label = QString::number(value);
        painter.drawText(left - 30, y + 5, label);
    }
}

QPointF ChartWidget::dataToPoint(int time, int population) const
{
    int left = 80;
    int top = 80;
    int right = width() - 40;
    int bottom = height() - 80;

    int maxTime = m_statistics->getMaxTime();
    int maxPop = m_statistics->getMaxPopulation();

    if (maxTime == 0 || maxPop == 0) return QPointF(left, bottom);

    float x = left + (time * (right - left)) / (float)maxTime;
    float y = bottom - (population * (bottom - top)) / (float)maxPop;

    return QPointF(x, y);
}

void ChartWidget::drawCurves(QPainter &painter)
{
    // Кривая людей (синяя)
    if (!m_humanData.isEmpty()) {
        painter.setPen(QPen(QColor(0, 100, 255), 3));
        painter.setBrush(Qt::NoBrush);

        QPainterPath humanPath;
        humanPath.moveTo(dataToPoint(m_humanData[0].first, m_humanData[0].second));

        for (int i = 1; i < m_humanData.size(); i++) {
            humanPath.lineTo(dataToPoint(m_humanData[i].first, m_humanData[i].second));
        }
        painter.drawPath(humanPath);

        // Точки данных
        painter.setBrush(QColor(0, 100, 255));
        for (int i = 0; i < m_humanData.size(); i += qMax(1, m_humanData.size() / 20)) {
            QPointF point = dataToPoint(m_humanData[i].first, m_humanData[i].second);
            painter.drawEllipse(point, 4, 4);
        }
    }

    // Кривая зомби (красная)
    if (!m_zombieData.isEmpty()) {
        painter.setPen(QPen(QColor(255, 100, 100), 3));
        painter.setBrush(Qt::NoBrush);

        QPainterPath zombiePath;
        zombiePath.moveTo(dataToPoint(m_zombieData[0].first, m_zombieData[0].second));

        for (int i = 1; i < m_zombieData.size(); i++) {
            zombiePath.lineTo(dataToPoint(m_zombieData[i].first, m_zombieData[i].second));
        }
        painter.drawPath(zombiePath);

        // Точки данных
        painter.setBrush(QColor(255, 100, 100));
        for (int i = 0; i < m_zombieData.size(); i += qMax(1, m_zombieData.size() / 20)) {
            QPointF point = dataToPoint(m_zombieData[i].first, m_zombieData[i].second);
            painter.drawEllipse(point, 4, 4);
        }
    }
}

void ChartWidget::drawLegend(QPainter &painter)
{
    int legendX = width() - 200;
    int legendY = 100;

    painter.setFont(QFont("Arial", 10));

    // Люди
    painter.setPen(QPen(QColor(0, 100, 255), 2));
    painter.drawLine(legendX, legendY, legendX + 30, legendY);
    painter.setBrush(QColor(0, 100, 255));
    painter.drawEllipse(legendX + 12, legendY - 3, 6, 6);
    painter.setPen(Qt::black);
    painter.drawText(legendX + 40, legendY + 5, "Люди");

    // Зомби
    painter.setPen(QPen(QColor(255, 100, 100), 2));
    painter.drawLine(legendX, legendY + 30, legendX + 30, legendY + 30);
    painter.setBrush(QColor(255, 100, 100));
    painter.drawEllipse(legendX + 12, legendY + 27, 6, 6);
    painter.setPen(Qt::black);
    painter.drawText(legendX + 40, legendY + 35, "Зомби");
}
