#include "constraint.h"
#include <cmath>

namespace ConstraintSolver {

static void applyBounce(Particle& p, const QVector2D& n, float restitution) {
    float vn = QVector2D::dotProduct(p.v, n);
     // Disregard micro bounces
    if (vn < -10.0f) {
        p.v -= (1.0f + restitution) * vn * n;
    }
}

void solvePlane(Particle& p, const Plane& plane, float restitution) {
    float dist = QVector2D::dotProduct(p.p_tilde - plane.p_c, plane.n_c) - p.r;
    if (dist < 0.0f) {
        // Push ball out of wall and apply speed
        p.p_tilde -= dist * plane.n_c;
        applyBounce(p, plane.n_c, restitution);
    }
}

void solveStaticCircle(Particle& p, const StaticCircle& circle, float restitution) {
    QVector2D diff = p.p_tilde - circle.c;
    float d = diff.length();
    float sdf = d - (circle.R + p.r);

    if (sdf < 0.0f && d > 1e-6f) {
        // Move particle out of static circle
        QVector2D n = diff / d;
        p.p_tilde -= sdf * n;
        applyBounce(p, n, restitution);
    }
}

void solveParticleCollision(Particle& pi, Particle& pj, float restitution) {
    QVector2D diff = pi.p_tilde - pj.p_tilde;
    float d = diff.length();
    float overlap = (pi.r + pj.r) - d;


    if (overlap > 0.0f && d > 1e-6f) {
        float w_sum = pi.inv_m + pj.inv_m;
        // Check if at least one ball can move
        if (w_sum <= 0.0f) return;

        QVector2D n = diff / d;
        pi.p_tilde += (pi.inv_m / w_sum) * overlap * n;
        pj.p_tilde -= (pj.inv_m / w_sum) * overlap * n;

        // Relative velocity bounce along collision normal
        QVector2D v_rel = pi.v - pj.v;
        float vn = QVector2D::dotProduct(v_rel, n);
        if (vn < -10.0f) {
            float impulse = -(1.0f + restitution) * vn / w_sum;
            pi.v += impulse * pi.inv_m * n;
            pj.v -= impulse * pj.inv_m * n;
        }
    }
}

void solveDistanceLink(std::vector<Particle>& particles, const DistanceLink& link, float sub_dt) {
    Particle& pi = particles[link.i];
    Particle& pj = particles[link.j];

    QVector2D diff = pi.p - pj.p;
    float d = diff.length();
    if (d < 1e-6f) return;

    float stretch = d - link.L;
    if (stretch <= 0.0f) return; // Let solveParticleCollision handle pushing apart

    QVector2D n = diff / d;
    float v_rel = QVector2D::dotProduct(pi.v - pj.v, n);
    float force = link.gamma * stretch + 8.0f * v_rel;

    pi.v -= force * pi.inv_m * sub_dt * n;
    pj.v += force * pj.inv_m * sub_dt * n;
}

}
