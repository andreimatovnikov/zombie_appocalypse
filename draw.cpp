#include "draw.h"
#include "human.h"
#include "zombie.h"
#include <QPainter>
#include <QRandomGenerator>
#include <QDebug>
#include <QPainter>
#include <QPushButton>
#include <QVBoxLayout>
#include <QLabel>
#include <iostream>

Draw::Draw(QWidget *parent)
    : QWidget(parent), m_nextId(0)
{
    setMinimumSize(300, 400);
    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &Draw::simulationTick);
}

Draw::~Draw()
{
    deleteAllAgents();

}

void Draw::deleteAllAgents()
{
    qDeleteAll(m_agents);
    m_agents.clear();
    m_nextId = 0;
}

void Draw::addAgent(Agent* agent)
{
    agent->setId(m_nextId++);
    m_agents.append(agent);
    update();
}

void Draw::addZombie(int x, int y)
{
    addAgent(new Zombie(x, y, m_nextId));
    emit statsUpdated(humanCount(), zombieCount());
}

void Draw::addHuman(int x, int y)
{
    addAgent(new Human(x, y, m_nextId));
    emit statsUpdated(humanCount(), zombieCount());
}

void Draw::clearAll()
{
    deleteAllAgents();
    update();
    emit statsUpdated(0, 0);
}

void Draw::startSimulation()
{
    if (!m_timer->isActive()) {
        m_timer->start(100);
    }
    m_time = 0;
    m_humans.clear();
    m_zombies.clear();
}

void Draw::stopSimulation()
{
    m_timer->stop();

    QWidget *win = new QWidget();
    win->setWindowTitle("График симуляции");
    win->setFixedSize(500, 400);

    QPixmap pixmap(450, 300);
    pixmap.fill(Qt::white);

    if (!m_humans.isEmpty()) {
        QPainter p(&pixmap);
        p.setRenderHint(QPainter::Antialiasing);

        int w = pixmap.width();
        int h = pixmap.height();
        int margin = 40;

        int maxVal = 0;
        for (int val : m_humans) if (val > maxVal) maxVal = val;
        for (int val : m_zombies) if (val > maxVal) maxVal = val;
        if (maxVal == 0) maxVal = 1;

        p.setPen(QPen(QColor(200, 200, 200), 1));

        for (int i = 0; i <= 10; i++) {
            int x = margin + i * (w - 2*margin) / 10;
            p.drawLine(x, margin, x, h - margin);
        }

        for (int i = 0; i <= 10; i++) {
            int y = margin + i * (h - 2*margin) / 10;
            p.drawLine(margin, y, w - margin, y);
        }

        p.setPen(QPen(Qt::black, 2));

        p.drawLine(margin, margin, margin, h - margin);

        p.drawLine(margin, h - margin, w - margin, h - margin);

        p.drawLine(margin, margin, margin - 5, margin + 10);
        p.drawLine(margin, margin, margin + 5, margin + 10);

        p.drawLine(w - margin, h - margin, w - margin - 10, h - margin - 5);
        p.drawLine(w - margin, h - margin, w - margin - 10, h - margin + 5);

        p.setPen(Qt::black);
        QFont font = p.font();
        font.setPointSize(9);
        p.setFont(font);

        p.drawText(w/2 - 30, h - 10, "Время (тики)");

        p.save();
        p.translate(15, h/2);
        p.rotate(-90);
        p.drawText(0, 0, "Количество");
        p.restore();

        font.setPointSize(8);
        p.setFont(font);

        for (int i = 0; i <= 10; i++) {
            int y = margin + i * (h - 2*margin) / 10;
            int value = maxVal - i * maxVal / 10;

            p.drawLine(margin - 5, y, margin + 5, y);

            p.drawText(margin - 35, y + 3, QString::number(value));
        }

        for (int i = 0; i <= 10; i++) {
            int x = margin + i * (w - 2*margin) / 10;
            int timeValue = i * m_humans.size() / 10;

            p.drawLine(x, h - margin - 5, x, h - margin + 5);

            if (i % 2 == 0) {
                p.drawText(x - 10, h - margin + 20, QString::number(timeValue));
            }
        }

        p.setPen(QPen(Qt::blue, 2));
        for (int i = 1; i < m_humans.size(); i++) {
            int x1 = margin + (i-1) * (w - 2*margin) / qMax(1, m_humans.size()-1);
            int x2 = margin + i * (w - 2*margin) / qMax(1, m_humans.size()-1);
            int y1 = h - margin - m_humans[i-1] * (h - 2*margin) / maxVal;
            int y2 = h - margin - m_humans[i] * (h - 2*margin) / maxVal;

            p.drawLine(x1, y1, x2, y2);

            if (i % 10 == 0) {
                p.setBrush(Qt::blue);
                p.drawEllipse(QPoint(x2, y2), 3, 3);
            }
        }

        p.setPen(QPen(Qt::red, 2));
        for (int i = 1; i < m_zombies.size(); i++) {
            int x1 = margin + (i-1) * (w - 2*margin) / qMax(1, m_zombies.size()-1);
            int x2 = margin + i * (w - 2*margin) / qMax(1, m_zombies.size()-1);
            int y1 = h - margin - m_zombies[i-1] * (h - 2*margin) / maxVal;
            int y2 = h - margin - m_zombies[i] * (h - 2*margin) / maxVal;

            p.drawLine(x1, y1, x2, y2);

            if (i % 10 == 0) {
                p.setBrush(Qt::red);
                p.drawEllipse(QPoint(x2, y2), 3, 3);
            }
        }

        int legendX = w - 120;
        int legendY = margin + 20;

        p.setPen(Qt::black);
        p.setBrush(Qt::blue);
        p.drawRect(legendX, legendY, 12, 12);
        p.drawText(legendX + 20, legendY + 10, "Люди");

        p.setBrush(Qt::red);
        p.drawRect(legendX, legendY + 25, 12, 12);
        p.drawText(legendX + 20, legendY + 35, "Зомби");

        p.setPen(Qt::darkGreen);
        font.setPointSize(10);
        p.setFont(font);
        p.drawText(legendX, legendY + 60,
                  QString("Всего тиков: %1").arg(m_humans.size()));
        p.drawText(legendX, legendY + 80,
                  QString("Максимум: %1").arg(maxVal));

        p.end();
    } else {
        QPainter p(&pixmap);
        p.drawText(pixmap.rect().center(), "Нет данных для графика");
        p.end();
    }

    QLabel *graphLabel = new QLabel(win);
    graphLabel->setGeometry(25, 20, 450, 300);
    graphLabel->setPixmap(pixmap);

    QLabel *infoLabel = new QLabel(win);
    infoLabel->setGeometry(25, 330, 450, 40);

    QString infoText;
    if (!m_humans.isEmpty()) {
        infoText = QString("Итоги: Начало - %1 людей, %2 зомби | Конец - %3 людей, %4 зомби")
                   .arg(m_humans.first())
                   .arg(m_zombies.first())
                   .arg(m_humans.last())
                   .arg(m_zombies.last());
    } else {
        infoText = "Симуляция не запускалась";
    }

    infoLabel->setText(infoText);
    infoLabel->setAlignment(Qt::AlignCenter);

    win->show();
}

bool Draw::isRunning() const
{
    return m_timer->isActive();
}

int Draw::humanCount() const
{
    return std::count_if(m_agents.begin(), m_agents.end(),
        [](const Agent* a) { return a->get_type() == agentType::HUMAN; });
}

int Draw::zombieCount() const
{
    return std::count_if(m_agents.begin(), m_agents.end(),
        [](const Agent* a) { return a->get_type() == agentType::ZOMBIE; });
}

int Draw::totalAgents() const
{
    return m_agents.size();
}

Agent* Draw::findClosestHuman(const QPoint &pos) const
{
    Agent* closest = nullptr;
    double minDist = 1e9;

    for (Agent* agent : m_agents) {
        if (agent->get_type() == agentType::HUMAN) {
            double dist = agent->distanceTo(pos);
            if (dist < minDist) {
                minDist = dist;
                closest = agent;
            }
        }
    }

    return closest;
}

Agent* Draw::findClosestZombie(const QPoint &pos) const
{
    Agent* closest = nullptr;
    double minDist = 1e9;

    for (Agent* agent : m_agents) {
        if (agent->get_type() == agentType::ZOMBIE) {
            double dist = agent->distanceTo(pos);
            if (dist < minDist) {
                minDist = dist;
                closest = agent;
            }
        }
    }

    return closest;
}

void Draw::simulationTick()
{
    m_humans.append(humanCount());
    m_zombies.append(zombieCount());
    m_time += 100;
    updateAgents();
    checkInfections();
    update();
    emit statsUpdated(humanCount(), zombieCount());
}

void Draw::updateAgents()
{
    QVector<Agent*> humans;
       QVector<Agent*> zombies;

       for (Agent* agent : m_agents) {
           if (agent->get_type() == agentType::HUMAN) {
               humans.append(agent);
           } else {
               zombies.append(agent);
           }
       }

    for (Agent* agent : zombies) {
        Zombie* zombie = static_cast<Zombie*>(agent);

        QVector<Agent*> visibleHumans;
        for (Agent* human : humans) {
            if (zombie->distanceTo(human) <= zombie->searchRadius()) {
                visibleHumans.append(human);
            }
        }


        if (!visibleHumans.isEmpty()) {
            Agent* target = zombie->chooseTarget(visibleHumans);
            if (target) {
                zombie->setTarget(target->position());
            }
        } else {
            zombie->setTarget(QPoint());
        }


        QVector<Agent*> nearbyZombies;
        for (Agent* otherZombie : zombies) {
            if (otherZombie != zombie &&
                zombie->distanceTo(otherZombie) <= zombie->safetyRadius()) {
                nearbyZombies.append(otherZombie);
            }
        }


        if (!nearbyZombies.isEmpty()) {
            Agent* closestZombie = nullptr;
            double minDist = 1e9;
            for (Agent* otherZombie : nearbyZombies) {
                double dist = zombie->distanceTo(otherZombie);
                if (dist < minDist) {
                    minDist = dist;
                    closestZombie = otherZombie;
                }
            }

            if (closestZombie) {
                QVector2D away(zombie->position() - closestZombie->position());
                if (away.length() > 0) {
                    away.normalize();
                    QPoint avoidPoint = zombie->position() + away.toPoint() * 100;
                    zombie->setAvoidTarget(avoidPoint);
                }
            }
        } else {
            zombie->setAvoidTarget(QPoint());
        }
        if (m_forceFieldType != ForceFieldType::NONE) {
            QVector2D force = calculateForceAtPoint(zombie->position(), zombie);
            zombie->applyForce(force);
        }
    }

    for (Agent* agent : humans) {
        Human* human = static_cast<Human*>(agent);

        QVector<Agent*> visibleZombies;
        for (Agent* zombie : zombies) {
            if (human->distanceTo(zombie) <= human->observationRadius()) {
                visibleZombies.append(zombie);
            }
        }

        if (!visibleZombies.isEmpty()) {
            Agent* threat = human->chooseThreat(visibleZombies);
            if (threat) {
                human->setAvoidTarget(threat->position());
            }
        } else {
            human->setAvoidTarget(QPoint());
        }

        QVector<Agent*> nearbyHumans;
        for (Agent* otherHuman : humans) {
            if (otherHuman != human &&
                human->distanceTo(otherHuman) <= human->safetyRadius()) {
                nearbyHumans.append(otherHuman);
            }
        }

        if (!nearbyHumans.isEmpty()) {
            Agent* closestHuman = nullptr;
            double minDist = 1e9;
            for (Agent* otherHuman : nearbyHumans) {
                double dist = human->distanceTo(otherHuman);
                if (dist < minDist) {
                    minDist = dist;
                    closestHuman = otherHuman;
                }
            }

            if (closestHuman) {
                QVector2D away(human->position() - closestHuman->position());
                if (away.length() > 0) {
                    away.normalize();
                    QPoint avoidPoint = human->position() + away.toPoint() * 100;
                    human->setTarget(avoidPoint);
                }
            }
        } else {
            human->setTarget(QPoint());
        }
           if (m_forceFieldType != ForceFieldType::NONE) {
               QVector2D force = calculateForceAtPoint(human->position(), human);
               human->applyForce(force);
           }
    }

    for (Agent* agent : m_agents) {
        agent->move(width(), height());

        QPoint pos = agent->position();
        int radius = agent->radius();
        pos.setX(qMax(radius, qMin(width() - radius, pos.x())));
        pos.setY(qMax(radius, qMin(height() - radius, pos.y())));
        agent->setPosition(pos);
    }
}

void Draw::checkInfections()
{
    QVector<Agent*> toInfect;

    for (Agent* zombie : m_agents) {
        if (zombie->get_type() != agentType::ZOMBIE) continue;

        for (Agent* human : m_agents) {
            if (human->get_type() != agentType::HUMAN) continue;

            if (zombie->distanceTo(human) < zombie->infectionRadius()) {
                toInfect.append(human);
            }
        }
    }

    for (Agent* human : toInfect) {
        infectHuman(human);
    }
}

void Draw::infectHuman(Agent* human)
{

    Zombie* newZombie = new Zombie(human->position().x(),
                                  human->position().y(),
                                  human->id());

    newZombie->setInfected(true);
    newZombie->setColor(QColor(255, 0, 0));

    for (int i = 0; i < m_agents.size(); ++i) {
        if (m_agents[i]->id() == human->id()) {
            delete m_agents[i];
            m_agents[i] = newZombie;
            break;
        }
    }

    QTimer::singleShot(0, [newZombie]() {
        newZombie->setColor(QColor(100, 255, 100));
    });

}

QVector2D Draw::calculateForceAtPoint(const QPoint& point, const Agent* agent)
{
    QVector2D force(0, 0);

    switch (m_forceFieldType) {
    case ForceFieldType::CONSTANT:
        force = QVector2D(0.5, 0);
        break;

    case ForceFieldType::GRAVITY_CUP: {

        QPoint cupCenter(width() / 2, height() / 2);

        QVector2D toCenter(cupCenter - point);
        float distanceToCenter = toCenter.length();

        if (distanceToCenter > 10) {
            float gravity = m_gravityStrength / (distanceToCenter * distanceToCenter);
            toCenter.normalize();
            force = toCenter * gravity;

            float angleFromCenter = atan2(toCenter.y(), toCenter.x());
            float tiltEffect = sin(angleFromCenter - m_cupAngle) * 0.2;

            QVector2D tangent(-toCenter.y(), toCenter.x());
            force += tangent * tiltEffect;
        }
        break;
    }

    case ForceFieldType::VORTEX:
        QPoint vortexCenter(width() / 2, height() / 2);
        QVector2D toVortex(vortexCenter - point);
        float distance = toVortex.length();

        if (distance > 10) {
            QVector2D tangent(-toVortex.y(), toVortex.x());
            tangent.normalize();

            QVector2D radial = toVortex.normalized();

            force = tangent * 0.3f - radial * 0.1f;
        }
        break;
   }
    return force;
}


void Draw::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

       QPainter painter(this);
       painter.fillRect(rect(), Qt::white);

       if (m_forceFieldType != ForceFieldType::NONE) {
           paintForceField(painter);
       }

    painter.setPen(QPen(QColor(230, 230, 230), 1));
    for (int x = 0; x < width(); x += 20) {
        painter.drawLine(x, 0, x, height());
    }
    for (int y = 0; y < height(); y += 20) {
        painter.drawLine(0, y, width(), y);
    }

    painter.setRenderHint(QPainter::Antialiasing);

    for (const Agent* agent : m_agents) {
        QPoint pos = agent->position();

        if (agent->get_type() == agentType::ZOMBIE) {
            const Zombie* zombie = static_cast<const Zombie*>(agent);

            // Зона поиска - используем QRect для устранения неоднозначности
            /*painter.setPen(QPen(QColor(255, 100, 100, 50), 1));
            painter.setBrush(Qt::NoBrush);
            int searchRad = zombie->searchRadius();
            painter.drawEllipse(QRect(pos.x() - searchRad,
                                     pos.y() - searchRad,
                                     searchRad * 2,
                                     searchRad * 2));

            // Зона безопасности
            painter.setPen(QPen(QColor(100, 255, 100, 50), 1));
            int safetyRad = zombie->safetyRadius();
            painter.drawEllipse(QRect(pos.x() - safetyRad,
                                     pos.y() - safetyRad,
                                     safetyRad * 2,
                                     safetyRad * 2));

            */painter.setBrush(zombie->color());
            painter.setPen(QPen(Qt::darkRed, 2));


        } else if (agent->get_type() == agentType::HUMAN) {
            const Human* human = static_cast<const Human*>(agent);

            // Зона наблюдения
           /* painter.setPen(QPen(QColor(100, 100, 255, 50), 1));
            painter.setBrush(Qt::NoBrush);
            int obsRad = human->observationRadius();
            painter.drawEllipse(QRect(pos.x() - obsRad,
                                     pos.y() - obsRad,
                                     obsRad * 2,
                                     obsRad * 2));

            // Зона безопасности
            painter.setPen(QPen(QColor(100, 255, 100, 50), 1));
            int safetyRad = human->safetyRadius();
            painter.drawEllipse(QRect(pos.x() - safetyRad,
                                     pos.y() - safetyRad,
                                     safetyRad * 2,
                                     safetyRad * 2));

            */painter.setBrush(human->color());
            painter.setPen(QPen(Qt::darkBlue, 2));
        }

        int agentRad = agent->radius();
        painter.drawEllipse(QRect(pos.x() - agentRad,
                                 pos.y() - agentRad,
                                 agentRad * 2,
                                 agentRad * 2));

        painter.setPen(QPen(Qt::black, 1));
        QPoint directionPoint(
            pos.x() + cos(agent->direction()) * 15,
            pos.y() + sin(agent->direction()) * 15
        );
        painter.drawLine(pos, directionPoint);

        painter.setPen(Qt::white);
        painter.drawText(pos.x() - 5,
                        pos.y() + 5,
                        QString::number(agent->id()));
    }

    painter.setPen(Qt::black);
    painter.drawText(10, 20, QString("Люди: %1").arg(humanCount()));
    painter.drawText(10, 40, QString("Зомби: %1").arg(zombieCount()));
    painter.drawText(10, 60, QString("Всего: %1").arg(totalAgents()));

    if (isRunning()) {
        painter.setPen(Qt::darkGreen);
        painter.drawText(width() - 120, 20, "▶ Симуляция");
    }
}

void Draw::paintForceField(QPainter &painter)
{
    painter.save();
    painter.setOpacity(0.3);

    int gridSize = 40;
    int arrowLength = 15;

    for (int x = gridSize; x < width(); x += gridSize) {
        for (int y = gridSize; y < height(); y += gridSize) {
            QPoint point(x, y);
            QVector2D force = calculateForceAtPoint(point);

            if (force.length() > 0.01) {
                float strength = qMin(force.length() * 10.0f, 1.0f);
                QColor color;

                switch (m_forceFieldType) {
                case ForceFieldType::CONSTANT:
                    color = QColor(100, 150, 255, 150);
                    break;
                case ForceFieldType::GRAVITY_CUP:
                    color = QColor(255, 100, 100, 150);
                    break;
                case ForceFieldType::VORTEX:
                    color = QColor(100, 255, 100, 150);
                    break;
                default:
                    color = Qt::gray;
                }

                painter.setPen(QPen(color, 2));

                force.normalize();
                force *= arrowLength;

                QPoint endPoint(x + force.x(), y + force.y());
                painter.drawLine(x, y, endPoint.x(), endPoint.y());

                float angle = atan2(force.y(), force.x());
                QPoint tip1(
                    endPoint.x() - cos(angle - M_PI/6) * 5,
                    endPoint.y() - sin(angle - M_PI/6) * 5
                );
                QPoint tip2(
                    endPoint.x() - cos(angle + M_PI/6) * 5,
                    endPoint.y() - sin(angle + M_PI/6) * 5
                );
                painter.drawLine(endPoint, tip1);
                painter.drawLine(endPoint, tip2);
            }
        }
    }

    if (m_forceFieldType == ForceFieldType::GRAVITY_CUP) {
        painter.setPen(QPen(Qt::red, 2));
        painter.setBrush(QBrush(QColor(255, 100, 100, 100)));
        painter.drawEllipse(m_gravityCenter, 10, 10);

        painter.setPen(QPen(Qt::darkRed, 2, Qt::DashLine));
        QPoint tiltEnd(
            m_gravityCenter.x() + cos(m_cupAngle) * 50,
            m_gravityCenter.y() + sin(m_cupAngle) * 50
        );
        painter.drawLine(m_gravityCenter, tiltEnd);
    }

    painter.restore();
}
