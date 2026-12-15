#ifndef CANVASWIDGET_H
#define CANVASWIDGET_H

#include <QWidget>
#include <QTimer>
#include <QMouseEvent>
#include <QKeyEvent>
#include "solver.h"

enum class SpawnMode {
    Normal,
    Static,
    Linked
};

class CanvasWidget : public QWidget {
    Q_OBJECT

public:
    explicit CanvasWidget(QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;
    void keyPressEvent(QKeyEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;
    void createGrid();

private slots:
    void onTick();
    void spawnAtCursor();
    void spawnAt(QVector2D spawnPosition);

private:
    Solver m_solver;
    QTimer* m_timer;
    QTimer* m_spawnTimer;
    QVector2D m_mousePos;
    SpawnMode m_mode = SpawnMode::Normal;
    int m_lastLinkedIdx = -1;
    int m_lastColor = 0;
    const float m_dt = 1.0f / 60.0f;
};

#endif
