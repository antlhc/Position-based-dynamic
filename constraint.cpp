#include "constraint.h"
#include <cmath>

namespace ConstraintSolver {

void solveGroundPlane(Particle& p, const Plane& plane) {
    float dist = QVector2D::dotProduct(p.p_tilde - plane.p_c, plane.n_c) - p.r;
    if (dist < 0.0f) {
        QVector2D q_c = p.p_tilde - QVector2D::dotProduct(p.p_tilde - plane.p_c, plane.n_c) * plane.n_c;
        float C = QVector2D::dotProduct(p.p_tilde - q_c, plane.n_c) - p.r;
        p.p_tilde += -C * plane.n_c;
    }
}

void solveStaticCircle(Particle& p, const StaticCircle& circle) {
    QVector2D diff = p.p_tilde - circle.c;
    float d = diff.length();
    if (d < 1e-6f) return;

    float sdf = d - circle.R - p.r;
    if (sdf < 0.0f) {
        QVector2D n_c = diff / d;
        QVector2D p_c = p.p_tilde - sdf * n_c;
        solveGroundPlane(p, { p_c, n_c });
    }
}

void solveParticleCollision(Particle& pi, Particle& pj) {
    QVector2D x_ji = pi.p_tilde - pj.p_tilde;
    float dist = x_ji.length();
    float C = dist - (pi.r + pj.r);

    if ((C < 0.0f) && (dist > 1e-6)) {
        float w_sum = pi.inv_m + pj.inv_m;
        if (w_sum <= 0.0f) return;

        QVector2D dir = x_ji / dist;
        pi.p_tilde += -(pi.inv_m / w_sum) * C * dir;
        pj.p_tilde +=  (pj.inv_m / w_sum) * C * dir;
    }
}

void solveDistanceLink(std::vector<Particle>& particles, const DistanceLink& link, int n_substeps) {
    Particle& pi = particles[link.i];
    Particle& pj = particles[link.j];

    QVector2D x_ji = pi.p_tilde - pj.p_tilde;
    float dist = x_ji.length();
    if (dist < 1e-6f) return;

    float w_sum = pi.inv_m + pj.inv_m;
    if (w_sum <= 0.0f) return;

    float C = dist - link.L;
    float beta = 1.0f - std::pow(1.0f - link.gamma, 1.0f / static_cast<float>(n_substeps));
    QVector2D dir = x_ji / dist;

    pi.p_tilde += -(pi.inv_m / w_sum) * beta * C * dir;
    pj.p_tilde +=  (pj.inv_m / w_sum) * beta * C * dir;
}

}
