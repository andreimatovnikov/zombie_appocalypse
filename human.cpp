#include "human.h"
#include <QRandomGenerator>
#include <algorithm>
#include <numeric>

Human::Human(int x, int y, int id)
    : Agent(x, y, id)
{
    m_color = Qt::blue;
    m_speed = 1.5;
    m_mass = 0.8;
}

Agent* Human::chooseThreat(const QVector<Agent*>& zombies)
{
    if (zombies.isEmpty()) return nullptr;

    switch (m_targetStrategy) {
    case TargetStrategy::CLOSEST: {
        Agent* closest = nullptr;
        double minDist = 1e9;
        for (Agent* zombie : zombies) {
            double dist = distanceTo(zombie);
            if (dist < minDist) {
                minDist = dist;
                closest = zombie;
            }
        }
        return closest;
    }

    case TargetStrategy::CLUSTER_CENTER: {
        QPoint center = calculateZombieClusterCenter(zombies);
        Agent* closestToCenter = nullptr;
        double minDistToCenter = 1e9;
        for (Agent* zombie : zombies) {
            double dist = QVector2D(zombie->position() - center).length();
            if (dist < minDistToCenter) {
                minDistToCenter = dist;
                closestToCenter = zombie;
            }
        }
        return closestToCenter;
    }

    case TargetStrategy::RANDOM: {
        int idx = QRandomGenerator::global()->bounded(zombies.size());
        return zombies[idx];
    }

    default:
        return nullptr;
    }
}

QPoint Human::calculateZombieClusterCenter(const QVector<Agent*>& zombies)
{
    if (zombies.isEmpty()) return QPoint();

    int sumX = 0, sumY = 0;
    for (Agent* zombie : zombies) {
        sumX += zombie->position().x();
        sumY += zombie->position().y();
    }

    return QPoint(sumX / zombies.size(), sumY / zombies.size());
}

void Human::avoid(const QPoint& threat)
{
    QVector2D away(m_position - threat);
    if (away.length() > 0) {
        away.normalize();
        m_direction = atan2(away.y(), away.x());
        m_avoidTarget = threat;
    }
}
