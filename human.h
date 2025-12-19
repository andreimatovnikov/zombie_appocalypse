#ifndef HUMAN_H
#define HUMAN_H

#include "agent.h"
#include <QVector>

class Human : public Agent
{
public:
    Human(int x, int y, int id);
    agentType get_type() const override { return agentType::HUMAN; }

    double observationRadius() const override { return m_observationRadius; }
    double safetyRadius() const override { return m_safetyRadius; }

    Agent* chooseThreat(const QVector<Agent*>& zombies);
    QPoint calculateZombieClusterCenter(const QVector<Agent*>& zombies);

    void avoid(const QPoint& threat);

private:
    double m_observationRadius = 150;
    double m_safetyRadius = 40;
};

#endif // HUMAN_H
