#include "statistics.h"
#include <QDebug>

Statistics::Statistics()
{
    m_startTime = QTime::currentTime();
}

void Statistics::record(int timeMs, int humans, int zombies)
{
    m_humanData.append(qMakePair(timeMs, humans));
    m_zombieData.append(qMakePair(timeMs, zombies));
}

void Statistics::clear()
{
    m_humanData.clear();
    m_zombieData.clear();
    m_startTime = QTime::currentTime();
}

int Statistics::getMaxTime() const
{
    if (m_humanData.isEmpty()) return 0;
    return m_humanData.last().first;
}

int Statistics::getMaxPopulation() const
{
    int max = 0;
    for (const auto& point : m_humanData) {
        if (point.second > max) max = point.second;
    }
    for (const auto& point : m_zombieData) {
        if (point.second > max) max = point.second;
    }
    return max;
}

QString Statistics::getSummary() const
{
    if (m_humanData.isEmpty()) return "Нет данных";

    int duration = getMaxTime();
    int initialHumans = m_humanData.first().second;
    int finalHumans = m_humanData.last().second;
    int finalZombies = m_zombieData.last().second;

    return QString("Длительность: %1 сек\n"
                   "Начало: %2 человек\n"
                   "Конец: %3 человек, %4 зомби\n"
                   "Выжило: %5%")
           .arg(duration / 1000.0, 0, 'f', 1)
           .arg(initialHumans)
           .arg(finalHumans)
           .arg(finalZombies)
           .arg((finalHumans * 100.0 / initialHumans), 0, 'f', 1);
}
