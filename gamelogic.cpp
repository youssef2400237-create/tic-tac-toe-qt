using namespace std;
#include "gamelogic.h"
#include <vector>
#include <random>
GameLogic::GameLogic()
{
    reset();
}
void GameLogic::reset()
{
    for (auto &row : board_)
        for (auto &c : row)
            c = Cell::Empty;
    turn_ = Cell::X;
}
bool GameLogic::makeMove(int row, int col)
{
    if (row < 0 || row > 2 || col < 0 || col > 2) return false;
    if (board_[row][col] != Cell::Empty) return false;
    if (isWin() || isDraw()) return false;
    board_[row][col] = turn_;
    turn_ = (turn_ == Cell::X) ? Cell::O : Cell::X;
    return true;
}
Cell GameLogic::cellAt(int row, int col) const
{
    if (row < 0 || row > 2 || col < 0 || col > 2) return Cell::Empty;
    return board_[row][col];
}
Cell GameLogic::currentPlayer() const
{
    return turn_;
}
bool GameLogic::checkWinFor(Cell p) const
{
    for (int r = 0; r < 3; ++r)
        if (board_[r][0] == p && board_[r][1] == p && board_[r][2] == p)
            return true;
    for (int c = 0; c < 3; ++c)
        if (board_[0][c] == p && board_[1][c] == p && board_[2][c] == p)
            return true;
    if (board_[0][0] == p && board_[1][1] == p && board_[2][2] == p) return true;
    if (board_[0][2] == p && board_[1][1] == p && board_[2][0] == p) return true;
    return false;
}
bool GameLogic::isWin() const
{
    return checkWinFor(Cell::X) || checkWinFor(Cell::O);
}
bool GameLogic::isDraw() const
{
    if (isWin()) return false;
    for (const auto &row : board_)
        for (const auto &c : row)
            if (c == Cell::Empty) return false;
    return true;
}
Cell GameLogic::winner() const
{
    if (checkWinFor(Cell::X)) return Cell::X;
    if (checkWinFor(Cell::O)) return Cell::O;
    return Cell::Empty;
}
pair<int, int> GameLogic::getRandomMove()        
{
    vector<pair<int, int>> emptyCells;
    for (int r = 0; r < 3; r++) {
        for (int c = 0; c < 3; c++) {
            if (board_[r][c] == Cell::Empty) {
                emptyCells.push_back({ r,c });
            }
        }
    }
    if (emptyCells.empty()) return { -1,-1 };
    static mt19937 gen(random_device{}());
uniform_int_distribution<> dis(0, emptyCells.size() - 1);
    return emptyCells[dis(gen)];
}