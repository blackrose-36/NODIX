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
    xUndoUsed = false;
    oUndoUsed = false;
    undoEligiblePlayer = '-';
    // Clear previous game records
    undoStack.clear();
    moveHistory.clearHistory();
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
    if (isGameOver())
    return false;
    // Save previous game state
    char previousPlayer = currentPlayer;
    char previousWinner = winner;

    int previousXCoins = xCoinsPlaced;
    int previousOCoins = oCoinsPlaced;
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
    // Record placement in Undo Stack
    undoStack.push(-1, position, currentPlayer,
        previousPlayer, previousWinner,
        previousXCoins, previousOCoins
    );

    // Record placement in Move History
    moveHistory.addMove(-1, position, currentPlayer);
    undoEligiblePlayer = currentPlayer;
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
    if (isGameOver())
    return false;
    // Check whether placement phase is complete
    if (!isPlacementComplete())
        return false;

    // Check direct connection between positions
    if (!graph.areConnected(from, to))
        return false;
    // Save previous game state
    char previousPlayer = currentPlayer;
    char previousWinner = winner;

    int previousXCoins = xCoinsPlaced;
    int previousOCoins = oCoinsPlaced;
    // Move the current player's coin
    if (!board.movePiece(from, to, currentPlayer))
        return false;
    // Record movement in Undo Stack
    undoStack.push(from, to, currentPlayer,
        previousPlayer, previousWinner,
        previousXCoins, previousOCoins
    );

    // Record movement in Move History
    moveHistory.addMove(from, to, currentPlayer);
    undoEligiblePlayer = currentPlayer;
    // Switch turn after successful movement
    // Check for a winner
    winner = checkWinner(board);

    // Switch turn only if nobody has won
    if (winner == '-')
    {
        switchTurn();
    }

    return true;
    }

// Check all possible winning combinations
char Game::checkWinner(const Board& board) const
{
    const int winningLines[8][3] =
    {
        {0, 1, 2},  // Top row
        {3, 4, 5},  // Middle row
        {6, 7, 8},  // Bottom row

        {0, 3, 6},  // Left column
        {1, 4, 7},  // Middle column
        {2, 5, 8},  // Right column

        {0, 4, 8},  // Diagonal
        {2, 4, 6}   // Opposite diagonal
    };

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
// Undo the most recent game action

bool Game::undoLastMove(Board& board)
{
    // Check whether an Undo is available
    if (undoEligiblePlayer == '-')
        return false;

    if (undoEligiblePlayer == 'X' && xUndoUsed)
        return false;

    if (undoEligiblePlayer == 'O' && oUndoUsed)
        return false;

    UndoMove move;

    if (!undoStack.pop(move))
        return false;

    // Verify that the latest move belongs to the eligible player
    if (move.player != undoEligiblePlayer)
    {
        undoStack.push(
            move.from, move.to, move.player,
            move.previousPlayer, move.previousWinner,
            move.previousXCoins, move.previousOCoins
        );

        return false;
    }

    // Undo placement
    if (move.from == -1)
    {
        if (!board.removePiece(move.to, move.player))
        {
            undoStack.push(
                move.from, move.to, move.player,
                move.previousPlayer, move.previousWinner,
                move.previousXCoins, move.previousOCoins
            );

            return false;
        }
    }
    // Undo movement
    else
    {
        if (!board.movePiece(move.to, move.from, move.player))
        {
            undoStack.push(
                move.from, move.to, move.player,
                move.previousPlayer, move.previousWinner,
                move.previousXCoins, move.previousOCoins
            );

            return false;
        }
    }

    // Restore previous game state
    currentPlayer = move.previousPlayer;
    winner = move.previousWinner;

    xCoinsPlaced = move.previousXCoins;
    oCoinsPlaced = move.previousOCoins;

    // Consume this player's Undo token
    if (move.player == 'X')
        xUndoUsed = true;
    else
        oUndoUsed = true;

    // Clear Undo eligibility
    undoEligiblePlayer = '-';

    // Remove move from history
    moveHistory.removeLastMove();

    return true;
}

// Display complete move history
void Game::displayMoveHistory() const
{
    moveHistory.displayHistory();
}