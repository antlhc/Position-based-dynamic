#include "mainwindow.h"
#include "canvaswidget.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle("Position-Based Dynamics");
    setCentralWidget(new CanvasWidget(this));
}

MainWindow::~MainWindow()
{
}
