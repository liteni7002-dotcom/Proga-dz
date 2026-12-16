#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , firstNum(0.0)
    , waitingForOperand(true)
    , isPoweredOn(true)
{
    ui->setupUi(this);

    updateDisplay("0");

    QList<QPushButton*> digitButtons = {
        ui->pushButton0, ui->pushButton00,
        ui->pushButton1, ui->pushButton2, ui->pushButton3,
        ui->pushButton4, ui->pushButton5, ui->pushButton6,
        ui->pushButton7, ui->pushButton8, ui->pushButton9
    };
    for (QPushButton *btn : digitButtons) {
        connect(btn, &QPushButton::clicked, this, &MainWindow::digitClicked);
    }

    connect(ui->pushButton_16, &QPushButton::clicked, this, &MainWindow::dotClicked);

    connect(ui->pushButtonpl,  &QPushButton::clicked, this, &MainWindow::operatorClicked);
    connect(ui->pushButtonmin, &QPushButton::clicked, this, &MainWindow::operatorClicked);
    connect(ui->pushButtonx,   &QPushButton::clicked, this, &MainWindow::operatorClicked);
    connect(ui->pushButtondel, &QPushButton::clicked, this, &MainWindow::operatorClicked);

    connect(ui->pushButtonrav, &QPushButton::clicked, this, &MainWindow::equalClicked);
    connect(ui->pushButtonc,   &QPushButton::clicked, this, &MainWindow::clearClicked);
    connect(ui->pushButtonOn,  &QPushButton::clicked, this, &MainWindow::powerClicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::updateDisplay(const QString &text)
{
    ui->textBrowser->setText(text);
    ui->textBrowser->setAlignment(Qt::AlignRight);
}


void MainWindow::digitClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    QString digit = btn->text();
    QString current = ui->textBrowser->toPlainText();


    if (waitingForOperand || current == "Ошибка: деление на 0") {
        if (digit == "00") digit = "0"; // Не даем начать число с двух нулей
        updateDisplay(digit);
        waitingForOperand = false;
        return;
    }


    if (current == "0") {
        if (digit == "0" || digit == "00") return;
        updateDisplay(digit);
    } else if (current == "-0") {
        if (digit == "0" || digit == "00") return;
        updateDisplay("-" + digit);
    } else {
        updateDisplay(current + digit);
    }
}


void MainWindow::dotClicked()
{
    QString current = ui->textBrowser->toPlainText();

    if (waitingForOperand || current == "Ошибка: деление на 0") {
        updateDisplay("0.");
        waitingForOperand = false;
        return;
    }


    if (!current.contains('.')) {
        updateDisplay(current + ".");
    }
}


void MainWindow::operatorClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    QString clickedOp = btn->text();
    QString current = ui->textBrowser->toPlainText();


    if (clickedOp == "-" && pendingOperator.isEmpty() && waitingForOperand && current == "0") {
        updateDisplay("-");
        waitingForOperand = false;
        return;
    }


    if (waitingForOperand && !pendingOperator.isEmpty()) {
        pendingOperator = clickedOp;
        return;
    }

    double operand = current.toDouble();


    if (!pendingOperator.isEmpty()) {
        if (!calculate(operand)) {
            return;
        }
    } else {
        firstNum = operand;
    }

    pendingOperator = clickedOp;
    waitingForOperand = true;
}


bool MainWindow::calculate(double rightOperand)
{
    if (pendingOperator == "+") {
        firstNum += rightOperand;
    } else if (pendingOperator == "-") {
        firstNum -= rightOperand;
    } else if (pendingOperator == "*" || pendingOperator.toLower() == "x" || pendingOperator == "×") {
        firstNum *= rightOperand;
    } else if (pendingOperator == "/" || pendingOperator == "÷") {
        if (qFuzzyIsNull(rightOperand)) {
            updateDisplay("Ошибка: деление на 0");
            firstNum = 0.0;
            pendingOperator.clear();
            waitingForOperand = true;
            return false;
        }
        firstNum /= rightOperand;
    }


    updateDisplay(QString::number(firstNum, 'g', 12));
    return true;
}


void MainWindow::equalClicked()
{
    if (pendingOperator.isEmpty() || waitingForOperand) return;

    double operand = ui->textBrowser->toPlainText().toDouble();
    if (calculate(operand)) {
        pendingOperator.clear();
        waitingForOperand = true;
    }
}


void MainWindow::clearClicked()
{
    firstNum = 0.0;
    pendingOperator.clear();
    waitingForOperand = true;
    updateDisplay("0");
}


void MainWindow::powerClicked()
{
    isPoweredOn = !isPoweredOn;


    QList<QPushButton*> allButtons = this->findChildren<QPushButton*>();
    for (QPushButton *btn : allButtons) {
        if (btn != ui->pushButtonOn) {
            btn->setEnabled(isPoweredOn);
        }
    }

    if (isPoweredOn) {
        clearClicked();
    } else {
        ui->textBrowser->clear();
    }
}
