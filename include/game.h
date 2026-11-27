#ifndef GAME_H
#define GAME_H

class Game
{
private:
    char currentPlayer;

public:
    void initializePlayers();
    void displayCurrentPlayer() const;
    void switchTurn();
    char getPlayerPiece() const;
};

#endif
