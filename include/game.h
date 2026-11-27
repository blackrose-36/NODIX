
#ifndef GAME_H
#define GAME_H

#include "board.h"

class Game
{
private:
    char currentPlayer;

    int xCoinsPlaced;
    int oCoinsPlaced;

public:
    void initializePlayers();
    void displayCurrentPlayer() const;
    void switchTurn();
    char getPlayerPiece() const;

    bool placeCoin(Board& board, int position);
    bool isPlacementComplete() const;
};

#endif
