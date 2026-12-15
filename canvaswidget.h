#ifndef CANVASWIDGET_H
#define CANVASWIDGET_H

#include <QWidget>
#include <QTimer>
#include <QMouseEvent>
#include "solver.h"

class CanvasWidget : public QWidget {
    Q_OBJECT

public:
    explicit CanvasWidget(QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private slots:
    void onTick();
    void spawnBall();

private:
    Solver m_solver;
    QTimer* m_timer;
    QTimer* m_spawnTimer;
    QVector2D m_mousePos;
    const float m_dt = 1.0f / 60.0f;
};

#endif
