#ifndef CONSTRAINT_H
#define CONSTRAINT_H

#include "particle.h"
#include <QVector2D>
#include <vector>

struct Plane {
    QVector2D p_c;
    QVector2D n_c;
};

struct StaticCircle {
    QVector2D c;
    float R;
};

struct DistanceLink {
    int i;
    int j;
    float L;
    float gamma = 300.0f;   // Spring stiffness
    float damping = 8.0f;   // Spring damping
};

namespace ConstraintSolver {
void solvePlane(Particle& p, const Plane& plane, float restitution);
void solveStaticCircle(Particle& p, const StaticCircle& circle, float restitution);
void solveParticleCollision(Particle& pi, Particle& pj, float restitution);
void solveDistanceLink(std::vector<Particle>& particles, const DistanceLink& link, float sub_dt);
}

#endif
