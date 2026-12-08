#include "canvas.h"
#include <QPainter>

PhysicsCanvas::PhysicsCanvas(QWidget *parent)
    : QWidget(parent) {

    connect(&m_timer, &QTimer::timeout, this, &PhysicsCanvas::stepPhysics);
    m_timer.start(16); // ~60 FPS
}

void PhysicsCanvas::stepPhysics() {
    update();
}

void PhysicsCanvas::paintEvent(QPaintEvent *) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // Background
    painter.fillRect(rect(), QColor(24, 24, 28));

    // Brush
    painter.setBrush(QColor(80, 170, 255));
    painter.setPen(Qt::NoPen);
}
