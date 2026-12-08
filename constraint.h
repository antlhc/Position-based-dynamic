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
    float gamma;
};

namespace ConstraintSolver {
void solveGroundPlane(Particle& p, const Plane& plane);
void solveStaticCircle(Particle& p, const StaticCircle& circle);
void solveParticleCollision(Particle& pi, Particle& pj);
void solveDistanceLink(std::vector<Particle>& particles, const DistanceLink& link, int n_substeps);
}

#endif
