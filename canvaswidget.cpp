#include "canvaswidget.h"
#include <QPainter>
#include <QRandomGenerator>
#include <algorithm>

CanvasWidget::CanvasWidget(QWidget* parent) : QWidget(parent) {
    setMinimumSize(800, 600);
    setStyleSheet("background-color: #1e1e24;");
    setFocusPolicy(Qt::StrongFocus);

    m_timer = new QTimer(this);
    connect(m_timer, &QTimer::timeout, this, &CanvasWidget::onTick);
    m_timer->start(16);

    m_spawnTimer = new QTimer(this);
    connect(m_spawnTimer, &QTimer::timeout, this, &CanvasWidget::spawnAtCursor);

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

void CanvasWidget::spawnAtCursor() {
    if (m_mode == SpawnMode::Normal) {
        float radius = QRandomGenerator::global()->bounded(12, 24);
        QColor color = QColor::fromHsv(QRandomGenerator::global()->bounded(360), 180, 240);
        m_solver.addParticle(Particle(m_mousePos, radius, radius * 0.1f, QVector2D(0, 0), color));
    }
    else if (m_mode == SpawnMode::Static) {
        m_solver.addStaticCircle({ m_mousePos, 30.0f });
    }
    else if (m_mode == SpawnMode::Linked) {
        int newIdx = static_cast<int>(m_solver.getParticles().size());
        m_solver.addParticle(Particle(m_mousePos, 14.0f, 1.0f, QVector2D(0, 0), QColor(240, 170, 60)));

        if (m_lastLinkedIdx != -1) {
            float targetDist = m_solver.getParticles()[m_lastLinkedIdx].r + m_solver.getParticles()[newIdx].r;
            m_solver.addLink({ m_lastLinkedIdx, newIdx, targetDist });
        }
        m_lastLinkedIdx = newIdx;
    }
    update();
}

void CanvasWidget::spawnAt(QVector2D spawnPosition) {
    if (m_mode == SpawnMode::Normal) {
        float radius = QRandomGenerator::global()->bounded(12, 24);
        QColor color = QColor::fromHsv(QRandomGenerator::global()->bounded(360), 180, 240);
        m_solver.addParticle(Particle(spawnPosition, radius, radius * 0.1f, QVector2D(0, 0), color));
    }
    else if (m_mode == SpawnMode::Static) {
        m_solver.addStaticCircle({ spawnPosition, 30.0f });
    }
    update();
}

void CanvasWidget::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::RightButton) {
        m_spawnTimer->stop();
        m_lastLinkedIdx = -1;

        if (m_mode == SpawnMode::Normal) m_mode = SpawnMode::Static;
        else if (m_mode == SpawnMode::Static) m_mode = SpawnMode::Linked;
        else m_mode = SpawnMode::Normal;

        update();
    }
    else if (event->button() == Qt::LeftButton) {
        m_mousePos = QVector2D(event->position().x(), event->position().y());
        m_lastLinkedIdx = -1;
        spawnAtCursor();

        if (m_mode != SpawnMode::Static) {
            m_spawnTimer->start(100);
        }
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
        m_lastLinkedIdx = -1;
    }
}

void CanvasWidget::keyPressEvent(QKeyEvent* event) {
    if (event->key() == Qt::Key_C) {
        m_spawnTimer->stop();
        m_lastLinkedIdx = -1;
        m_solver.clear();
        update();
    }
    else if (event->key() == Qt::Key_G) { // create grid
        createGrid();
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

    painter.setPen(QPen(QColor(160, 160, 175), 2));
    painter.setBrush(QColor(80, 80, 95));
    for (const auto& c : m_solver.getCircles()) {
        painter.drawEllipse(QPointF(c.c.x(), c.c.y()), c.R, c.R);
    }

    const auto& particles = m_solver.getParticles();
    painter.setPen(QPen(QColor(240, 200, 100), 3));
    for (const auto& link : m_solver.getLinks()) {
        const auto& p1 = particles[link.i].p;
        const auto& p2 = particles[link.j].p;
        painter.drawLine(QPointF(p1.x(), p1.y()), QPointF(p2.x(), p2.y()));
    }

    painter.setPen(Qt::NoPen);
    for (const auto& p : particles) {
        painter.setBrush(p.color);
        painter.drawEllipse(QPointF(p.p.x(), p.p.y()), p.r, p.r);
    }

    QString modeName = (m_mode == SpawnMode::Normal) ? "Normal Balls"
                       : (m_mode == SpawnMode::Static) ? "Static Circle"
                                                       : "Linked Chain";

    painter.setPen(Qt::white);
    painter.drawText(QPointF(margin, 25), "Mode: " + modeName + "  |  Right-Click: Switch  |  C: Clear");
}

void CanvasWidget::createGrid() {
    m_mode = SpawnMode::Static;
    QVector2D spawnPosition;
    for (int i=0; i<3; i++) {
        for (int j=0; j<7; j++) {
            QVector2D pos1(71+j*199, 120+180*i);
            QVector2D pos2(171+j*199, 210+180*i);
            spawnAt(pos1);
            spawnAt(pos2);
        }
        QVector2D pos1(71+7*199, 120+180*i);
        spawnAt(pos1);
    }

    for (int i=4; i<8; i++) {
        for (int j=0; j<7; j++) {
            QVector2D pos1(71+j*199, 660+60+30*i);
            spawnAt(pos1);
        }
        QVector2D pos1(71+7*199, 660+60+30*i);
        spawnAt(pos1);
    }
    m_mode = SpawnMode::Normal;
}
