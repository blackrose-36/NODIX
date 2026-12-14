
#include <iostream>
#include "../include/board.h"

using namespace std;

// Initialize all positions with '-'
void Board::initializeBoard()
{
    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            board[row][col] = '-';
        }
    }
}

// Display the current board
void Board::displayBoard() const
{
    cout << "\n";

    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            cout << " " << board[row][col] << " ";

            if (col < 2)
                cout << "|";
        }

        cout << endl;

        if (row < 2)
            cout << "-----------" << endl;
    }

    cout << endl;
}

// Display position numbers
void Board::displayPositions() const
{
    cout << "\n";

    int position = 0;

    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 3; col++)
        {
            cout << " " << position << " ";

            if (col < 2)
                cout << "|";

            position++;
        }

        cout << endl;

        if (row < 2)
            cout << "-----------" << endl;
    }

    cout << endl;
}

// Check whether position is between 0 and 8
bool Board::isValidPosition(int position) const
{
    return (position >= 0 && position <= 8);
}

// Check whether a position is empty
bool Board::isPositionEmpty(int position) const
{
    if (!isValidPosition(position))
        return false;

    int row = position / 3;
    int col = position % 3;

    return board[row][col] == '-';
}

// Place a player's coin
bool Board::placePiece(int position, char symbol)
{
    if (!isValidPosition(position))
        return false;

    if (symbol != 'X' && symbol != 'O')
        return false;

    if (!isPositionEmpty(position))
        return false;

    int row = position / 3;
    int col = position % 3;

    board[row][col] = symbol;

    return true;
}

// Return the value at a particular position
char Board::getPosition(int position) const
{
    if (!isValidPosition(position))
        return '\0';

    int row = position / 3;
    int col = position % 3;

    return board[row][col];
}

bool Board::movePiece(int from, int to, char symbol)
{
    // Check whether both positions are valid
    if (!isValidPosition(from) || !isValidPosition(to))
        return false;

    // Check whether symbol is valid
    if (symbol != 'X' && symbol != 'O')
        return false;

    // Check whether source contains the player's coin
    if (getPosition(from) != symbol)
        return false;

    // Check whether destination is empty
    if (!isPositionEmpty(to))
        return false;

    // Remove coin from source position
    int fromRow = from / 3;
    int fromCol = from % 3;

    board[fromRow][fromCol] = '-';

    // Place coin at destination
    int toRow = to / 3;
    int toCol = to % 3;

    board[toRow][toCol] = symbol;

    return true;
}
// Remove a player's coin from the board
bool Board::removePiece(int position, char symbol)
{
    if (!isValidPosition(position))
        return false;

    if (getPosition(position) != symbol)
        return false;

    int row = position / 3;
    int col = position % 3;

    board[row][col] = '-';

    return true;
}
