#ifndef STATISTICS_H
#define STATISTICS_H

#include <QVector>
#include <QPair>
#include <QString>
#include <QTime>

class Statistics
{
public:
    Statistics();

    void record(int timeMs, int humans, int zombies);
    void clear();

    QVector<QPair<int, int>> getHumanData() const { return m_humanData; }
    QVector<QPair<int, int>> getZombieData() const { return m_zombieData; }

    int getMaxTime() const;
    int getMaxPopulation() const;

    QString getSummary() const;

private:
    QVector<QPair<int, int>> m_humanData;    // <время, количество>
    QVector<QPair<int, int>> m_zombieData;   // <время, количество>
    QTime m_startTime;
};

#endif // STATISTICS_H
