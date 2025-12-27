#ifndef GAMELOGIC_H
#define GAMELOGIC_H

#include <array>

enum class CellState { EMPTY = 0, X = 1, O = 2 };
enum class BoardState { ACTIVE = 0, X_WON = 1, O_WON = 2, DRAW = 3 };

class UltimateBoard {
public:
    UltimateBoard();
    bool isValidMove(int boardIdx, int cellIdx);
    bool makeMove(int boardIdx, int cellIdx);
    BoardState checkGameWin();
private:
    std::array<std::array<CellState, 9>, 9> boards;
    std::array<BoardState, 9> boardStates;
    BoardState gameState;
    int nextBoardIndex;
    CellState currentPlayer;
};

#endif