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
}

void Solver::clearPlanes() {
    m_planes.clear();
}

void Solver::addContact(std::vector<Contact>& contacts, int idx, const QVector2D& n) {
    for (const auto& c : contacts) {
        if (c.particleIndex == idx && QVector2D::dotProduct(c.normal, n) > 0.99f) {
            return;
        }
    }
    contacts.push_back({ idx, n });
}

void Solver::step(float dt) {
    if (dt <= 0.0f) return;

    // 1. Apply external forces and save pre-collision velocity
    std::vector<QVector2D> v_old(m_particles.size());
    for (size_t i = 0; i < m_particles.size(); ++i) {
        auto& p = m_particles[i];
        if (p.inv_m > 0.0f && gravityEnabled) {
            p.v += dt * gravity;
        }
        v_old[i] = p.v;
    }

    // 2. Predict positions
    for (auto& p : m_particles) {
        p.p_tilde = p.p + dt * p.v;
    }

    // 3. Resolve constraints and record contact normals
    std::vector<Contact> contacts;
    for (int iter = 0; iter < constraintIterations; ++iter) {
        for (const auto& link : m_links) {
            ConstraintSolver::solveDistanceLink(m_particles, link, constraintIterations);
        }
        for (size_t i = 0; i < m_particles.size(); ++i) {
            for (size_t j = i + 1; j < m_particles.size(); ++j) {
                QVector2D diff = m_particles[i].p_tilde - m_particles[j].p_tilde;
                float dist = diff.length();
                if (dist < m_particles[i].r + m_particles[j].r && dist > 1e-6f) {
                    QVector2D n = diff / dist;
                    addContact(contacts, static_cast<int>(i), n);
                    addContact(contacts, static_cast<int>(j), -n);
                    ConstraintSolver::solveParticleCollision(m_particles[i], m_particles[j]);
                }
            }
        }
        for (size_t i = 0; i < m_particles.size(); ++i) {
            auto& p = m_particles[i];
            if (p.inv_m == 0.0f) continue;

            for (const auto& plane : m_planes) {
                float dist = QVector2D::dotProduct(p.p_tilde - plane.p_c, plane.n_c) - p.r;
                if (dist < 0.0f) {
                    addContact(contacts, static_cast<int>(i), plane.n_c);
                    ConstraintSolver::solveGroundPlane(p, plane);
                }
            }
            for (const auto& circle : m_circles) {
                QVector2D diff = p.p_tilde - circle.c;
                float d = diff.length();
                if (d > 1e-6f && (d - circle.R - p.r) < 0.0f) {
                    addContact(contacts, static_cast<int>(i), diff / d);
                    ConstraintSolver::solveStaticCircle(p, circle);
                }
            }
        }
    }

    // 4. Update positions and base PBD velocities
    for (auto& p : m_particles) {
        if (p.inv_m == 0.0f) continue;
        p.v = (p.p_tilde - p.p) / dt;
        p.p = p.p_tilde;
    }

    // 5. Apply 80% restitution on impacts while preserving tangential velocity
    for (const auto& c : contacts) {
        auto& p = m_particles[c.particleIndex];
        float vn_pre = QVector2D::dotProduct(v_old[c.particleIndex], c.normal);

        if (vn_pre < -1.0f) {
            QVector2D v_tangent = v_old[c.particleIndex] - vn_pre * c.normal;
            p.v = v_tangent + (-restitution * vn_pre) * c.normal;
            v_old[c.particleIndex] = p.v;
        }
    }
}
