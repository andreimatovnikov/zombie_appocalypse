#ifndef DRAW_H
#define DRAW_H

#include <QWidget>
#include <QTimer>
#include <QVector>
#include "agent.h"

class Draw : public QWidget
{
    Q_OBJECT

public:
    explicit Draw(QWidget *parent = nullptr);
    ~Draw();

    void addAgent(Agent* agent);
    void addZombie(int x, int y);
    void addHuman(int x, int y);
    void clearAll();

    void startSimulation();
    void stopSimulation();
    bool isRunning() const;

    int humanCount() const;
    int zombieCount() const;
    int totalAgents() const;

    enum class ForceFieldType {
            NONE,
            CONSTANT,
            GRAVITY_CUP,
            VORTEX
        };

    ForceFieldType forceFieldType() const { return m_forceFieldType; }

    void setGravityCenter(const QPoint& center) { m_gravityCenter = center; }
    void setGravityStrength(double strength) { m_gravityStrength = strength; }
    void setCupAngle(double angle) { m_cupAngle = angle; }
    void paintForceField(QPainter &painter);

signals:
    void statsUpdated(int humans, int zombies);
    void setForceFieldType(ForceFieldType type);


protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void simulationTick();

private:
    QVector<Agent*> m_agents;
    QTimer *m_timer;
    int m_nextId;

    void showChart();
    int m_time = 0;
    QVector<int> m_humans;
    QVector<int> m_zombies;

    void updateAgents();
    void checkInfections();
    void infectHuman(Agent* human);

    Agent* findClosestHuman(const QPoint &pos) const;
    Agent* findClosestZombie(const QPoint &pos) const;

    void deleteAllAgents();

    ForceFieldType m_forceFieldType = ForceFieldType::NONE;
    QPoint m_gravityCenter = QPoint(400, 300);
    double m_gravityStrength = 0.1;
    double m_cupAngle = 0.0;

    QVector2D calculateForceAtPoint(const QPoint& point, const Agent* agent = nullptr);
};

#endif // DRAW_H
