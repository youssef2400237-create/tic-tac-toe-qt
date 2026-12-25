using namespace std;
#ifndef MAINWINDOW_H
#define MAINWINDOW_H
#include <QMainWindow>
#include <QPushButton>
#include <QLabel>
#include <array>
#include "gamelogic.h"
class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override = default;
private slots:
    void handleButtonClicked();
    void onResetClicked();
private:
    void setupUI();
    void updateUI();
    QString cellToString(Cell c) const;
    GameLogic game_;
    array<array<QPushButton*, 3>, 3> buttons_;
    QLabel *statusLabel_;
    QPushButton *resetButton_;
    QPushButton *modeButton_;
    void setBoardEnabled(bool enabled); 
};
#endif 