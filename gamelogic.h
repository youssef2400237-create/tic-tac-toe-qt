using namespace std;
#ifndef GAMELOGIC_H
#define GAMELOGIC_H
#include <array>
#include <vector>
enum class Cell { Empty, X, O };
class GameLogic
{
public:
    GameLogic();
    bool makeMove(int row, int col);
    Cell cellAt(int row, int col) const;
    Cell currentPlayer() const;
    void reset();
    bool isWin() const;
    bool isDraw() const;
    Cell winner() const;
    enum class Mode { Local, Computer}; 
    void setMode(Mode m) { mode_ = m; } 
    Mode getMode() const { return mode_;} 
    pair<int, int> getRandomMove(); 
private:
    array<array<Cell, 3>, 3> board_;
    Cell turn_;
    bool checkWinFor(Cell p) const;
    Mode mode_ = Mode::Local;
};
#endif 