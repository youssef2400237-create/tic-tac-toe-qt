using namespace std;
#include "mainwindow.h"
#include <QGridLayout>
#include <QVBoxLayout>
#include <QWidget>
#include <QFont>
#include <QTimer>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
      statusLabel_(nullptr),
      resetButton_(nullptr)
{
    setupUI();
    updateUI();
}
void MainWindow::setupUI()
{
    QWidget *central = new QWidget(this);
    setCentralWidget(central);
    QVBoxLayout *mainLayout = new QVBoxLayout;
    central->setLayout(mainLayout);
    statusLabel_ = new QLabel(this);
    QFont font = statusLabel_->font();
    font.setPointSize(12);
    statusLabel_->setFont(font);
    statusLabel_->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(statusLabel_);
    QGridLayout *grid = new QGridLayout;
    grid->setSpacing(6);
    QFont btnFont;
    btnFont.setPointSize(24);
    btnFont.setBold(true);
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            QPushButton *b = new QPushButton;
            b->setFixedSize(120, 120);
            b->setFont(btnFont);
            b->setProperty("row", r);
            b->setProperty("col", c);
            grid->addWidget(b, r, c);
            buttons_[r][c] = b;
            connect(b, &QPushButton::clicked, this, &MainWindow::handleButtonClicked);
        }
    }
    mainLayout->addLayout(grid);
    resetButton_ = new QPushButton("Reset");
    resetButton_->setFixedHeight(36);
    mainLayout->addWidget(resetButton_);
    connect(resetButton_, &QPushButton::clicked, this, &MainWindow::onResetClicked);
    setWindowTitle("Tic Tac Toe");
    setMinimumSize(420, 520);
    modeButton_ = new QPushButton("Mode: Local 2P", this);  
    modeButton_->setFixedHeight(36);
    mainLayout->addWidget(modeButton_);
    connect(modeButton_, &QPushButton::clicked, [this]() {
            if (game_.getMode() == GameLogic::Mode::Local) {
                game_.setMode(GameLogic::Mode::Computer);
                modeButton_->setText("Mode: Vs Computer");
            }
            else {
                game_.setMode(GameLogic::Mode::Local);
                modeButton_->setText("Mode: Local 2P");
            }
        onResetClicked();                                       
    });
}
void MainWindow::handleButtonClicked()     
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;
    int r = btn->property("row").toInt();
    int c = btn->property("col").toInt();
    if (!game_.makeMove(r, c)) return;
    updateUI();
    if (game_.getMode() == GameLogic::Mode::Computer && !game_.isWin() && !game_.isDraw())
    {
        setBoardEnabled(false);
        QTimer::singleShot(1500, this, [this]() { 
            pair<int, int> compMove = game_.getRandomMove();
            game_.makeMove(compMove.first, compMove.second);
            updateUI();
            setBoardEnabled(true);
            });
    }
}
void MainWindow::onResetClicked()
{
    game_.reset();
    updateUI();
}
QString MainWindow::cellToString(Cell c) const
{
    switch (c) {
    case Cell::X: return "X";
    case Cell::O: return "O";
    default: return "";
    }
}
void MainWindow::updateUI()
{
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c) {
            Cell val = game_.cellAt(r, c);
            QPushButton* btn = buttons_[r][c];
            btn->setText(cellToString(val));
            if (val == Cell::X) {
                btn->setStyleSheet("color: red;");
            }
            else if (val == Cell::O) {
                btn->setStyleSheet("color: blue;");
            } 
            else {
                btn->setStyleSheet("");
            }
            bool occupied = (val != Cell::Empty);
            buttons_[r][c]->setEnabled(!occupied && !game_.isWin() && !game_.isDraw());
        }
    if (game_.isWin()) {
        Cell w = game_.winner();
        QString who = (w == Cell::X) ? "X" : "O";
        statusLabel_->setText(QString("Player %1 wins!").arg(who));
    } else if (game_.isDraw()) {
        statusLabel_->setText("Draw!");
    } else {
        Cell cur = game_.currentPlayer();
        QString who = (cur == Cell::X) ? "X" : "O";
        statusLabel_->setText(QString("Turn: %1").arg(who));
    }
}
void MainWindow::setBoardEnabled(bool enabled) {
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3;c++) {
            buttons_[r][c]->setEnabled(enabled);
        }
    }
    resetButton_->setEnabled(enabled);
    modeButton_->setEnabled(enabled);
}