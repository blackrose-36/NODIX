
#ifndef GAME_H
#define GAME_H
#include "undoStack.h"
#include "moveHistory.h"
#include "board.h"
#include "graph.h"

class Game
{
private:
    char currentPlayer;
    char winner;
    int xCoinsPlaced;
    int oCoinsPlaced;
    bool xUndoUsed;
    bool oUndoUsed;
    char undoEligiblePlayer;
    // Undo and Move History objects
    UndoStack undoStack;
    MoveHistory moveHistory;

public:
    void initializePlayers();
    void displayCurrentPlayer() const;
    void switchTurn();
    char getPlayerPiece() const;

    bool placeCoin(Board& board, int position);
    bool isPlacementComplete() const;
    bool moveCoin(Board& board, Graph& graph, int from, int to);
    char checkWinner(const Board& board) const;
    bool isGameOver() const;
    char getWinner() const;
    // Undo functionality
    bool undoLastMove(Board& board);

    // Move history
    void displayMoveHistory() const;
};

#endif
