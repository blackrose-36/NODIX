#include <iostream>
#include "game.h"

using namespace std;

// Initialize players and coin counts
void Game::initializePlayers()
{
    currentPlayer = 'X';

    xCoinsPlaced = 0;
    oCoinsPlaced = 0;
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

// Place a coin on the board
bool Game::placeCoin(Board& board, int position)
{
    // Check if placement phase is complete
    if (isPlacementComplete())
        return false;

    // Check if current player has already placed 3 coins
    if (currentPlayer == 'X' && xCoinsPlaced >= 3)
        return false;

    if (currentPlayer == 'O' && oCoinsPlaced >= 3)
        return false;

    // Try placing the coin on the board
    if (!board.placePiece(position, currentPlayer))
        return false;

    // Increase the coin count
    if (currentPlayer == 'X')
    {
        xCoinsPlaced++;
    }
    else
    {
        oCoinsPlaced++;
    }

    // Switch turn after successful placement
    switchTurn();

    return true;
}

// Check whether both players placed 3 coins
bool Game::isPlacementComplete() const
{
    return (xCoinsPlaced == 3 && oCoinsPlaced == 3);
}

bool Game::moveCoin(Board& board, Graph& graph, int from, int to)
{
    // Check whether placement phase is complete
    if (!isPlacementComplete())
        return false;

    // Check direct connection between positions
    if (!graph.areConnected(from, to))
        return false;

    // Move the current player's coin
    if (!board.movePiece(from, to, currentPlayer))
        return false;

    // Switch turn after successful movement
    switchTurn();

    return true;
}
