#include "solver.h"

void Solver::addParticle(const Particle& p) { m_particles.push_back(p); }
void Solver::addPlane(const Plane& plane) { m_planes.push_back(plane); }
void Solver::addStaticCircle(const StaticCircle& circle) { m_circles.push_back(circle); }
void Solver::addLink(int i, int j, float length, float gamma) {
    m_links.push_back({i, j, length, gamma});
}

void Solver::clear() {
    m_particles.clear();
    m_links.clear();
    m_circles.clear();
}

void Solver::clearPlanes() {
    m_planes.clear();
}

void Solver::step(float dt) {
    if (dt <= 0.0f) return;
    float sub_dt = dt / static_cast<float>(substeps);

    for (int s = 0; s < substeps; ++s) {
        // Integrate velocity & predict positions
        for (auto& p : m_particles) {
            if (p.inv_m == 0.0f) continue;
            if (gravityEnabled) p.v += sub_dt * gravity; // add gravity acceleration
            p.p_tilde = p.p + sub_dt * p.v; // update acceleration
        }

        // Solve constraints
        for (const auto& link : m_links) {
            ConstraintSolver::solveDistanceLink(m_particles, link, substeps);
        }
        for (size_t i = 0; i < m_particles.size(); ++i) {
            for (size_t j = i + 1; j < m_particles.size(); ++j) {
                ConstraintSolver::solveParticleCollision(m_particles[i], m_particles[j], restitution);
            }
        }
        for (auto& p : m_particles) {
            if (p.inv_m == 0.0f) continue;
            for (const auto& plane : m_planes) {
                ConstraintSolver::solvePlane(p, plane, restitution);
            }
            for (const auto& circle : m_circles) {
                ConstraintSolver::solveStaticCircle(p, circle, restitution);
            }
        }


        // Commit positions & adjust velocity for linked motion
        for (auto& p : m_particles) {
            if (p.inv_m == 0.0f) continue;
            if (!m_links.empty()) {
                // Blend PBD displacement velocity for stretchy/swinging links
                p.v = (p.p_tilde - p.p) / sub_dt;
            }
            p.p = p.p_tilde;
        }
    }
}
