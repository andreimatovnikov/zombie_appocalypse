#ifndef ZOMBIE_H
#define ZOMBIE_H

#include "agent.h"
#include <QVector>

class Zombie : public Agent
{
public:
    Zombie(int x, int y, int id);
    agentType get_type() const override { return agentType::ZOMBIE; }

    double searchRadius() const override { return m_searchRadius; }
    double safetyRadius() const override { return m_safetyRadius; }

    Agent* chooseTarget(const QVector<Agent*>& humans);
    QPoint calculateHumanClusterCenter(const QVector<Agent*>& humans);

    void setInfected(bool infected) { m_infected = infected; }
    bool isInfected() const { return m_infected; }

private:
    double m_searchRadius = 200;
    double m_safetyRadius = 50;
    bool m_infected = false;
};

#endif // ZOMBIE_H
