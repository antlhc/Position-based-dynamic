#ifndef SOLVER_H
#define SOLVER_H

#include "particle.h"
#include "constraint.h"
#include <vector>

class Solver {
public:
    void step(float dt);
    void addParticle(const Particle& p);
    void addPlane(const Plane& plane);
    void addStaticCircle(const StaticCircle& circle);
    void addLink(int i, int j, float length, float gamma = 0.80f);
    void clear();
    void clearPlanes();

    const std::vector<Particle>& getParticles() const { return m_particles; }
    const std::vector<Plane>& getPlanes() const { return m_planes; }
    const std::vector<StaticCircle>& getCircles() const { return m_circles; }
    const std::vector<DistanceLink>& getLinks() const { return m_links; }

    QVector2D gravity = QVector2D(0.0f, 980.0f);
    bool gravityEnabled = true;
    int substeps = 8;
    float restitution = 0.6f;

private:
    std::vector<Particle> m_particles;
    std::vector<Plane> m_planes;
    std::vector<StaticCircle> m_circles;
    std::vector<DistanceLink> m_links;
};

#endif
