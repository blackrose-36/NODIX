#include <iostream>
#include "game.h"

using namespace std;

// Initialize players
void Game::initializePlayers()
{
    currentPlayer = 'X';
}

// Display current player's turn
void Game::displayCurrentPlayer() const
{
    cout << "Player " << currentPlayer << "'s turn." << endl;
}

// Switch turn between X and O
void Game::switchTurn()
{
    if (currentPlayer == 'X')
    {
        currentPlayer = 'O';
    }
    else
    {
        currentPlayer = 'X';
    }
}

// Return current player's symbol
char Game::getPlayerPiece() const
{
    return currentPlayer;
}
