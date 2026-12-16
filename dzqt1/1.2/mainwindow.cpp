#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // На всякий случай задаем диапазон 0..10 для SpinBox и в коде
    ui->spinBox->setRange(0, 10);

    // Связываем каждый чекбокс со своим виджетом
    widgetMap[ui->checkBox_1] = ui->horizontalSlider;
    widgetMap[ui->checkBox_2] = ui->lineEdit;
    widgetMap[ui->checkBox_3] = ui->spinBox;

    // Подключаем все чекбоксы к ОДНОМУ универсальному слоту
    for (QCheckBox* cb : widgetMap.keys()) {
        connect(cb, &QCheckBox::toggled, this, &MainWindow::onCheckBoxToggled);
    }
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::onCheckBoxToggled(bool checked)
{
    // Определяем, какой именно чекбокс нажали
    QCheckBox* cb = qobject_cast<QCheckBox*>(sender());

    // Прячем или показываем связанный с ним виджет
    if (cb && widgetMap.contains(cb)) {
        widgetMap[cb]->setVisible(checked);
    }
}
