#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPainter>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , isDrawing(false)
    , colorIndex(0)
    , currentStyle(LineStyle)
{
    ui->setupUi(this);

    colors = {
        Qt::black,                  // чёрный
        Qt::red,                    // красный
        QColor(255, 105, 180),      // розовый
        QColor(255, 165, 0),        // оранжевый
        Qt::yellow,                 // жёлтый
        Qt::green,                  // зелёный
        Qt::blue                    // синий
    };

    canvas = QImage(size(), QImage::Format_RGB32);
    canvas.fill(Qt::white);

    connect(ui->pushButton_line,   &QPushButton::clicked, this, &MainWindow::setLineStyle);
    connect(ui->pushButton_circle, &QPushButton::clicked, this, &MainWindow::setCircleStyle);
    connect(ui->pushButton_square, &QPushButton::clicked, this, &MainWindow::setSquareStyle);
    connect(ui->pushButton_clear, &QPushButton::clicked, this, &MainWindow::clearCanvas);

    updateColorIndicator();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setLineStyle()
{
    currentStyle = LineStyle;
}

void MainWindow::setCircleStyle()
{
    currentStyle = CircleStyle;
}

void MainWindow::setSquareStyle()
{
    currentStyle = SquareStyle;
}

void MainWindow::clearCanvas()
{
    canvas.fill(Qt::white);
    update();
}

void MainWindow::updateColorIndicator()
{
    ui->label_color->setStyleSheet(QString("background-color: %1; border: 1px solid gray;").arg(colors[colorIndex].name()));
}

void MainWindow::paintEvent(QPaintEvent *event)
{
    QPainter painter(this);
    painter.drawImage(event->rect(), canvas, event->rect());
}

void MainWindow::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        lastPoint = event->pos();
        isDrawing = true;
        drawAt(event->pos());
    } else if (event->button() == Qt::RightButton) {
        colorIndex = (colorIndex + 1) % colors.size();
        updateColorIndicator();
    }
}

void MainWindow::mouseMoveEvent(QMouseEvent *event)
{
    if ((event->buttons() & Qt::LeftButton) && isDrawing) {
        drawAt(event->pos());
    }
}

void MainWindow::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton && isDrawing) {
        drawAt(event->pos());
        isDrawing = false;
    }
}

void MainWindow::drawAt(const QPoint &endPoint)
{
    QPainter painter(&canvas);
    painter.setRenderHint(QPainter::Antialiasing, true);

    QColor activeColor = colors[colorIndex];

    if (currentStyle == LineStyle) {
        painter.setPen(QPen(activeColor, 4, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        painter.drawLine(lastPoint, endPoint);
    } else if (currentStyle == CircleStyle) {
        painter.setPen(Qt::NoPen);
        painter.setBrush(activeColor);
        painter.drawEllipse(endPoint, 8, 8);
    } else if (currentStyle == SquareStyle) {
        painter.setPen(Qt::NoPen);
        painter.setBrush(activeColor);
        painter.drawRect(endPoint.x() - 8, endPoint.y() - 8, 16, 16);
    }

    lastPoint = endPoint;
    update();
}

void MainWindow::resizeEvent(QResizeEvent *event)
{
    if (width() > canvas.width() || height() > canvas.height()) {
        int newWidth = qMax(width() + 128, canvas.width());
        int newHeight = qMax(height() + 128, canvas.height());
        QImage newCanvas(newWidth, newHeight, QImage::Format_RGB32);
        newCanvas.fill(Qt::white);

        QPainter painter(&newCanvas);
        painter.drawImage(QPoint(0, 0), canvas);
        canvas = newCanvas;
    }
    QMainWindow::resizeEvent(event);
}
