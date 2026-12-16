#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    connect(ui->pushButton, &QPushButton::clicked, this, &MainWindow::onPushButtonClicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::onPushButtonClicked()
{
    QTextEdit* textEdit_left = ui->textEdit_left;
    QTextEdit* textEdit_right = ui->textEdit_right;
    QPushButton* button = ui->pushButton;
    button->setText(
        (button->text()=="->")? "<-" : "->"
                );

    QString temp = textEdit_left->toPlainText();
    textEdit_left->setPlainText(textEdit_right->toPlainText());
    textEdit_right->setPlainText(temp);
}

