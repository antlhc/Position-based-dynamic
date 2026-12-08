#ifndef PHYSICSCANVAS_H
#define PHYSICSCANVAS_H

#include <QWidget>
#include <QTimer>
#include <vector>

class PhysicsCanvas : public QWidget {
    Q_OBJECT

public:
    explicit PhysicsCanvas(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *event) override;

private slots:
    void stepPhysics();

private:
    QTimer m_timer;
};

#endif // PHYSICSCANVAS_H
