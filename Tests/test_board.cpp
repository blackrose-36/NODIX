
#include <iostream>
#include "../include/board.h"

using namespace std;

int main()
{
    Board gameBoard;

    gameBoard.initializeBoard();

    cout << "===== NODIX BOARD TESTING =====\n\n";

    // Test 1: Valid position
    cout << "Test 1 - Valid Position (5): ";
    if (gameBoard.isValidPosition(5))
        cout << "PASS\n";
    else
        cout << "FAIL\n";

    // Test 2: Empty position
    cout << "Test 2 - Empty Position (5): ";
    if (gameBoard.isPositionEmpty(5))
        cout << "PASS\n";
    else
        cout << "FAIL\n";

    // Test 3: Place coin
    cout << "Test 3 - Place X at position 5: ";
    if (gameBoard.placePiece(5, 'X'))
        cout << "PASS\n";
    else
        cout << "FAIL\n";

    // Test 4: Occupied position
    cout << "Test 4 - Place O at occupied position 5: ";
    if (!gameBoard.placePiece(5, 'O'))
        cout << "PASS\n";
    else
        cout << "FAIL\n";

    // Test 5: Invalid position
    cout << "Test 5 - Invalid Position (10): ";
    if (!gameBoard.placePiece(10, 'X'))
        cout << "PASS\n";
    else
        cout << "FAIL\n";

    // Test 6: Invalid symbol
    cout << "Test 6 - Invalid Symbol (A): ";
    if (!gameBoard.placePiece(2, 'A'))
        cout << "PASS\n";
    else
        cout << "FAIL\n";

    // Test 7: Get position
    cout << "Test 7 - Get Position (5): ";
    if (gameBoard.getPosition(5) == 'X')
        cout << "PASS\n";
    else
        cout << "FAIL\n";

    cout << "\n===== FINAL BOARD =====\n";
    gameBoard.displayBoard();

    return 0;
}
