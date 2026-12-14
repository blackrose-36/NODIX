
#include <iostream>
#include "board.h"

using namespace std;

int main()
{
    Board board;

    cout << "===== NODIX BOARD MOVEMENT TESTING =====\n\n";

    // Test 1: Move X from position 0 to position 1
    board.initializeBoard();
    board.placePiece(0, 'X');

    cout << "Test 1 - Valid movement: ";
    cout << (board.movePiece(0, 1, 'X') ? "PASS" : "FAIL") << endl;

    // Test 2: Source position becomes empty
    cout << "Test 2 - Source becomes empty: ";
    cout << (board.isPositionEmpty(0) ? "PASS" : "FAIL") << endl;

    // Test 3: Destination contains X
    cout << "Test 3 - Destination contains X: ";
    cout << (board.getPosition(1) == 'X' ? "PASS" : "FAIL") << endl;

    // Test 4: Reject movement from empty position
    board.initializeBoard();

    cout << "Test 4 - Reject empty source: ";
    cout << (!board.movePiece(0, 1, 'X') ? "PASS" : "FAIL") << endl;

    // Test 5: Reject movement to occupied position
    board.initializeBoard();
    board.placePiece(0, 'X');
    board.placePiece(1, 'O');

    cout << "Test 5 - Reject occupied destination: ";
    cout << (!board.movePiece(0, 1, 'X') ? "PASS" : "FAIL") << endl;

    // Test 6: Reject invalid source position
    cout << "Test 6 - Reject invalid source: ";
    cout << (!board.movePiece(-1, 1, 'X') ? "PASS" : "FAIL") << endl;

    // Test 7: Reject invalid destination position
    cout << "Test 7 - Reject invalid destination: ";
    cout << (!board.movePiece(0, 9, 'X') ? "PASS" : "FAIL") << endl;

    // Test 8: Reject invalid symbol
    cout << "Test 8 - Reject invalid symbol: ";
    cout << (!board.movePiece(0, 2, 'A') ? "PASS" : "FAIL") << endl;

    // Test 9: Reject moving opponent's coin
    board.initializeBoard();
    board.placePiece(0, 'O');

    cout << "Test 9 - Reject opponent's coin: ";
    cout << (!board.movePiece(0, 1, 'X') ? "PASS" : "FAIL") << endl;

    cout << "\nFinal Board:\n";
    board.displayBoard();

    return 0;
}
