#include "particle.h"

Particle::Particle(const QVector2D& pos, float radius, float mass,
                   const QVector2D& vel, const QColor& col)
    : p(pos),
    p_tilde(pos),
    v(vel),
    m(mass),
    inv_m(mass > 0.0f ? 1.0f / mass : 0.0f),
    r(radius),
    color(col) {}
