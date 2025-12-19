#include "agent.h"
#include <QRandomGenerator>
#include <QDebug>
#include <algorithm>

Agent::Agent(int x, int y, int id)
    : m_position(x, y), m_id(id), m_color(Qt::blue)
{
    m_direction = QRandomGenerator::global()->bounded(360) * M_PI / 180.0;
}

void Agent::move(int width, int height)
{
      m_velocity += m_acceleration;

      float maxSpeed = m_speed;
      if (m_velocity.length() > maxSpeed) {
          m_velocity.normalize();
          m_velocity *= maxSpeed;
      }

      if (!m_target.isNull()) {
          QVector2D toTarget(m_target - m_position);
          if (toTarget.length() > 0) {
              toTarget.normalize();
              m_velocity += toTarget * m_speed * 0.5f;
          }
      }

      if (!m_avoidTarget.isNull()) {
          QVector2D fromThreat(m_position - m_avoidTarget);
          if (fromThreat.length() > 0) {
              fromThreat.normalize();
              m_velocity += fromThreat * m_speed * 0.3f;
          }
      }

      m_position.setX(m_position.x() + m_velocity.x());
      m_position.setY(m_position.y() + m_velocity.y());

      if (m_velocity.length() > 0.1) {
          m_direction = atan2(m_velocity.y(), m_velocity.x());
      }

      m_acceleration = QVector2D(0, 0);

    QVector2D velocity(0, 0);

    if (!m_target.isNull()) {
        QVector2D toTarget(m_target - m_position);
        if (toTarget.length() > 0) {
            toTarget.normalize();
            velocity += toTarget * m_speed;
        }
    }

    if (!m_avoidTarget.isNull()) {
        QVector2D fromThreat(m_position - m_avoidTarget);
        if (fromThreat.length() > 0) {
            fromThreat.normalize();
            velocity += fromThreat * m_speed;
        }
    }


    if (velocity.length() == 0) {
        m_direction += (QRandomGenerator::global()->bounded(100) - 50) / 500.0;

        velocity.setX(cos(m_direction) * m_speed);
        velocity.setY(sin(m_direction) * m_speed);
    } else {
        m_direction = atan2(velocity.y(), velocity.x());

        if (velocity.length() > m_speed) {
            velocity.normalize();
            velocity *= m_speed;
        }
    }

    m_position.setX(m_position.x() + velocity.x());
    m_position.setY(m_position.y() + velocity.y());

    if (m_position.x() < m_radius) {
        m_position.setX(m_radius);
        m_direction = M_PI - m_direction;
    } else if (m_position.x() > width - m_radius) {
        m_position.setX(width - m_radius);
        m_direction = M_PI - m_direction;
    }

    if (m_position.y() < m_radius) {
        m_position.setY(m_radius);
        m_direction = -m_direction;
    } else if (m_position.y() > height - m_radius) {
        m_position.setY(height - m_radius);
        m_direction = -m_direction;
    }
}

double Agent::distanceTo(const QPoint& point) const
{
    return QVector2D(point - m_position).length();
}

double Agent::distanceTo(const Agent* other) const
{
    return distanceTo(other->position());
}

void Agent::applyForce(const QVector2D& force)
{
    m_acceleration += force / m_mass;
}

