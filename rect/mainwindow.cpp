#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QPainter>
#include <QFile>
#include <QTextStream>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    currentRect = QRect(150, 150, 120, 80);

    connect(ui->pushButton_save, &QPushButton::clicked, this, &MainWindow::saveRect);
    connect(ui->pushButton_load, &QPushButton::clicked, this, &MainWindow::loadRect);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::paintEvent(QPaintEvent *event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);

    painter.setPen(QPen(Qt::black, 2));
    painter.setBrush(QColor(100, 149, 237));

    painter.drawRect(currentRect);
}

void MainWindow::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        currentRect.moveCenter(event->pos());

        update();
    }
}

void MainWindow::saveRect()
{
    QFile file("rect_data.txt");
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Ошибка", "Не удалось открыть файл для записи!");
        return;
    }

    QTextStream out(&file);
    out << currentRect.x() << " "
        << currentRect.y() << " "
        << currentRect.width() << " "
        << currentRect.height();

    file.close();
    QMessageBox::information(this, "Успех", "Положение прямоугольника сохранено!");
}

void MainWindow::loadRect()
{
    QFile file("rect_data.txt");
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Ошибка", "Файл с сохранением не найден! Сначала нажмите «Сохранить».");
        return;
    }

    QTextStream in(&file);
    int x, y, w, h;
    in >> x >> y >> w >> h;
    file.close();

    currentRect = QRect(x, y, w, h);
    update();
}
