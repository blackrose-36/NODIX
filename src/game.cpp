#include <iostream>
#include "game.h"

using namespace std;

// Initialize players and coin counts
void Game::initializePlayers()
{
    currentPlayer = 'X';
    winner = '-';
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
    // Check winner after successful placement
    winner = checkWinner(board);

    // If a player has won, do not switch turn
    if (winner != '-')
        return true;

    // Switch turn if no winner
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

char Game::checkWinner(const Board& board) const
{
    // All 8 possible winning combinations
    int winningLines[8][3] =
    {
        {0, 1, 2},
        {3, 4, 5},
        {6, 7, 8},
        {0, 3, 6},
        {1, 4, 7},
        {2, 5, 8},
        {0, 4, 8},
        {2, 4, 6}
    };

    // Check each winning combination
    for (int i = 0; i < 8; i++)
    {
        int a = winningLines[i][0];
        int b = winningLines[i][1];
        int c = winningLines[i][2];

        char piece = board.getPosition(a);

        if (piece != '-' &&
            piece == board.getPosition(b) &&
            piece == board.getPosition(c))
        {
            return piece;
        }
    }

    // No winner found
    return '-';
}

bool Game::isGameOver() const
{
    return winner != '-';
}


// Return the winner
char Game::getWinner() const
{
    return winner;
}
