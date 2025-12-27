#include "GameLogic.h"

UltimateBoard::UltimateBoard()
{
    for (auto& board : boards)
        board.fill(CellState::EMPTY);

    boardStates.fill(BoardState::ACTIVE);

    gameState = BoardState::ACTIVE;
    nextBoardIndex = -1; // any board allowed
    currentPlayer = CellState::X;
}

// ---------- Helper: check 3x3 win ----------
static bool checkWin(const std::array<CellState, 9>& cells, CellState p)
{
    const int wins[8][3] = {
        {0,1,2},{3,4,5},{6,7,8},
        {0,3,6},{1,4,7},{2,5,8},
        {0,4,8},{2,4,6}
    };

    for (auto& w : wins)
        if (cells[w[0]] == p && cells[w[1]] == p && cells[w[2]] == p)
            return true;

    return false;
}

// ---------- Validate move ----------
bool UltimateBoard::isValidMove(int boardIdx, int cellIdx)
{
    if (gameState != BoardState::ACTIVE) return false;
    if (boardIdx < 0 || boardIdx >= 9) return false;
    if (cellIdx < 0 || cellIdx >= 9) return false;

    // Forced board rule
    if (nextBoardIndex != -1 && boardIdx != nextBoardIndex)
        return false;

    if (boardStates[boardIdx] != BoardState::ACTIVE)
        return false;

    return boards[boardIdx][cellIdx] == CellState::EMPTY;
}

// ---------- Execute move ----------
bool UltimateBoard::makeMove(int boardIdx, int cellIdx)
{
    if (!isValidMove(boardIdx, cellIdx))
        return false;

    boards[boardIdx][cellIdx] = currentPlayer;

    // Check small board win
    if (checkWin(boards[boardIdx], currentPlayer))
    {
        boardStates[boardIdx] =
            (currentPlayer == CellState::X) ? BoardState::X_WON : BoardState::O_WON;
    }
    else
    {
        // Check small board draw
        bool full = true;
        for (auto c : boards[boardIdx])
            if (c == CellState::EMPTY) full = false;

        if (full)
            boardStates[boardIdx] = BoardState::DRAW;
    }

    // Determine next forced board
    nextBoardIndex = cellIdx;
    if (boardStates[nextBoardIndex] != BoardState::ACTIVE)
        nextBoardIndex = -1;

    // Check global win
    gameState = checkGameWin();

    // Switch player
    currentPlayer = (currentPlayer == CellState::X) ? CellState::O : CellState::X;

    return true;
}

// ---------- Global win check ----------
BoardState UltimateBoard::checkGameWin()
{
    std::array<CellState, 9> meta{};

    for (int i = 0; i < 9; i++)
    {
        if (boardStates[i] == BoardState::X_WON) meta[i] = CellState::X;
        else if (boardStates[i] == BoardState::O_WON) meta[i] = CellState::O;
        else meta[i] = CellState::EMPTY;
    }

    if (checkWin(meta, CellState::X)) return BoardState::X_WON;
    if (checkWin(meta, CellState::O)) return BoardState::O_WON;

    bool finished = true;
    for (auto s : boardStates)
        if (s == BoardState::ACTIVE) finished = false;

    return finished ? BoardState::DRAW : BoardState::ACTIVE;
}
