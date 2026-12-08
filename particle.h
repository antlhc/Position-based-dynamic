#ifndef PARTICLE_H
#define PARTICLE_H

#include <QVector2D>
#include <QColor>

struct Particle {
    QVector2D p;
    QVector2D p_tilde;
    QVector2D v;
    float m;
    float inv_m;
    float r;
    QColor color;

    Particle(const QVector2D& pos, float radius = 15.0f, float mass = 1.0f,
             const QVector2D& vel = QVector2D(0.0f, 0.0f),
             const QColor& col = QColor(70, 150, 230));
};

#endif
