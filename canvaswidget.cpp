#include "canvaswidget.h"
#include <QPainter>
#include <QRandomGenerator>

CanvasWidget::CanvasWidget(QWidget* parent) : QWidget(parent) {
    setMinimumSize(800, 600);
    setStyleSheet("background-color: #1e1e24;");

    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &CanvasWidget::onTick);
    m_timer->start(16);

    m_spawnTimer = new QTimer(this);
    connect(m_spawnTimer, &QTimer::timeout, this, &CanvasWidget::spawnBall);
}

void CanvasWidget::resizeEvent(QResizeEvent* event) {
    QWidget::resizeEvent(event);
    float margin = 40.0f;
    m_solver.clearPlanes();
    m_solver.addPlane({ QVector2D(0.0f, height() - margin), QVector2D(0.0f, -1.0f) });
    m_solver.addPlane({ QVector2D(0.0f, margin), QVector2D(0.0f, 1.0f) });
    m_solver.addPlane({ QVector2D(margin, 0.0f), QVector2D(1.0f, 0.0f) });
    m_solver.addPlane({ QVector2D(width() - margin, 0.0f), QVector2D(-1.0f, 0.0f) });
}

void CanvasWidget::spawnBall() {
    float radius = QRandomGenerator::global()->bounded(12, 24);
    QColor color = QColor::fromHsv(QRandomGenerator::global()->bounded(360), 180, 240);

    m_solver.addParticle(Particle(m_mousePos, radius, radius * 0.1f, QVector2D(0, 0), color));
    update();
}

void CanvasWidget::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        m_mousePos = QVector2D(event->position().x(), event->position().y());
        spawnBall();
        m_spawnTimer->start(100);
    }
}

void CanvasWidget::mouseMoveEvent(QMouseEvent* event) {
    if (event->buttons() & Qt::LeftButton) {
        m_mousePos = QVector2D(event->position().x(), event->position().y());
    }
}

void CanvasWidget::mouseReleaseEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton) {
        m_spawnTimer->stop();
    }
}

void CanvasWidget::onTick() {
    m_solver.step(m_dt);
    update();
}

void CanvasWidget::paintEvent(QPaintEvent* /*event*/) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    float margin = 40.0f;
    painter.setPen(QPen(QColor(180, 180, 190), 2));
    painter.drawRect(QRectF(margin, margin, width() - 2 * margin, height() - 2 * margin));

    painter.setPen(Qt::NoPen);
    for (const auto& p : m_solver.getParticles()) {
        painter.setBrush(p.color);
        painter.drawEllipse(QPointF(p.p.x(), p.p.y()), p.r, p.r);
    }
}
