

#include <iostream>
#include "board.h"

using namespace std;

int main()
{
    Board gameBoard;

    // Initialize board
    gameBoard.initializeBoard();

    // Display empty board
    cout << "NODIX - BOARD POSITIONS" << endl;
    gameBoard.displayPositions();

    cout << "NODIX - GAME BOARD" << endl;
    gameBoard.displayBoard();

    // Test placing coins
    gameBoard.placePiece(0, 'X');
    gameBoard.placePiece(4, 'O');
    gameBoard.placePiece(8, 'X');

    // Display updated board
    cout << "BOARD AFTER PLACING COINS" << endl;
    gameBoard.displayBoard();

    return 0;
}
