#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void digitClicked();
    void dotClicked();
    void operatorClicked();
    void equalClicked();
    void clearClicked();
    void powerClicked();

private:
    Ui::MainWindow *ui;

    double firstNum;
    QString pendingOperator;
    bool waitingForOperand;
    bool isPoweredOn;

    void updateDisplay(const QString &text);
    bool calculate(double rightOperand);
};

#endif // MAINWINDOW_H