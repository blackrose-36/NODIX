
#ifndef GAME_H
#define GAME_H

#include "board.h"
#include "graph.h"

class Game
{
private:
    char currentPlayer;
    char winner;
    int xCoinsPlaced;
    int oCoinsPlaced;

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
};

#endif
