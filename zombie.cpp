#include "zombie.h"
#include <QRandomGenerator>
#include <algorithm>
#include <numeric>

Zombie::Zombie(int x, int y, int id)
    : Agent(x, y, id)
{
    m_color = Qt::green;
    m_speed = 1.0;
    m_mass = 1.2;
}

Agent* Zombie::chooseTarget(const QVector<Agent*>& humans)
{
    if (humans.isEmpty()) return nullptr;

    switch (m_targetStrategy) {
    case TargetStrategy::CLOSEST: {
        Agent* closest = nullptr;
        double minDist = 1e9;
        for (Agent* human : humans) {
            double dist = distanceTo(human);
            if (dist < minDist) {
                minDist = dist;
                closest = human;
            }
        }
        return closest;
    }

    case TargetStrategy::CLUSTER_CENTER: {
        QPoint center = calculateHumanClusterCenter(humans);
        Agent* closestToCenter = nullptr;
        double minDistToCenter = 1e9;
        for (Agent* human : humans) {
            double dist = QVector2D(human->position() - center).length();
            if (dist < minDistToCenter) {
                minDistToCenter = dist;
                closestToCenter = human;
            }
        }
        return closestToCenter;
    }

    case TargetStrategy::RANDOM: {
        int idx = QRandomGenerator::global()->bounded(humans.size());
        return humans[idx];
    }

    default:
        return nullptr;
    }
}

QPoint Zombie::calculateHumanClusterCenter(const QVector<Agent*>& humans)
{
    if (humans.isEmpty()) return QPoint();

    int sumX = 0, sumY = 0;
    for (Agent* human : humans) {
        sumX += human->position().x();
        sumY += human->position().y();
    }

    return QPoint(sumX / humans.size(), sumY / humans.size());
}
