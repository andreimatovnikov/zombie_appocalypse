#ifndef AGENT_H
#define AGENT_H

#include <QPoint>
#include <QColor>
#include <QVector2D>
#include <cmath>

enum agentType { HUMAN, ZOMBIE };

class Agent
{
public:
    Agent(int x, int y, int id);
    virtual ~Agent() = default;

    virtual agentType get_type() const = 0;

    QPoint position() const { return m_position; }
    void setPosition(const QPoint& pos) { m_position = pos; }
    int id() const { return m_id; }
    void setId(int id) { m_id = id; }
    QColor color() const { return m_color; }
    void setColor(const QColor& color) { m_color = color; }
    int radius() const { return m_radius; }
    double speed() const { return m_speed; }
    void setSpeed(double speed) { m_speed = speed; }
    double direction() const { return m_direction; }
    void setDirection(double dir) { m_direction = dir; }

    virtual double searchRadius() const { return 0; }
    virtual double observationRadius() const { return 0; }
    virtual double safetyRadius() const { return 0; }
    virtual double infectionRadius() const { return m_infectionRadius; }

    virtual void move(int width, int height);
    double distanceTo(const QPoint& point) const;
    double distanceTo(const Agent* other) const;

    void setTarget(const QPoint& target) { m_target = target; }
    QPoint target() const { return m_target; }
    void setAvoidTarget(const QPoint& target) { m_avoidTarget = target; }
    QPoint avoidTarget() const { return m_avoidTarget; }

    enum TargetStrategy {
        CLOSEST,
        CLUSTER_CENTER,
        RANDOM
    };

    void setTargetStrategy(TargetStrategy strategy) { m_targetStrategy = strategy; }
    TargetStrategy targetStrategy() const { return m_targetStrategy; }

    double mass() const { return m_mass; }
    void setMass(double mass) { m_mass = mass; }

   void applyForce(const QVector2D& force);
   QVector2D velocity() const { return m_velocity; }
   void setVelocity(const QVector2D& velocity) { m_velocity = velocity; }

protected:
    QPoint m_position;
    int m_id;
    QColor m_color;
    int m_radius = 30;
    double m_speed = 2.0;
    double m_direction = 0;
    double m_infectionRadius = 20;
    QPoint m_target;
    QPoint m_avoidTarget;
    TargetStrategy m_targetStrategy = TargetStrategy::CLOSEST;

    double m_mass = 1.0;
    QVector2D m_velocity = QVector2D(0, 0);
    QVector2D m_acceleration = QVector2D(0, 0);
};

#endif // AGENT_H
