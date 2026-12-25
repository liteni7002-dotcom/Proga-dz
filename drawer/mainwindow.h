#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QImage>
#include <QPoint>
#include <QColor>
#include <QList>
#include <QMouseEvent>
#include <QPaintEvent>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    enum PenStyle {
        LineStyle,
        CircleStyle,
        SquareStyle
    };

    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private slots:
    void setLineStyle();
    void setCircleStyle();
    void setSquareStyle();
    void clearCanvas();

private:
    Ui::MainWindow *ui;

    QImage canvas;
    bool isDrawing;
    QPoint lastPoint;

    QList<QColor> colors;
    int colorIndex;
    PenStyle currentStyle;

    void drawAt(const QPoint &endPoint);
    void updateColorIndicator();
};

#endif // MAINWINDOW_H
