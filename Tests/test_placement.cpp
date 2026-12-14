
#include <iostream>
#include "game.h"
#include "board.h"

using namespace std;

int main()
{
    Board board;
    Game game;

    board.initializeBoard();
    game.initializePlayers();

    cout << "===== NODIX PLACEMENT TESTING =====\n\n";

    // Test 1: First player is X
    cout << "Test 1 - Initial Player X: ";
    cout << (game.getPlayerPiece() == 'X' ? "PASS" : "FAIL") << endl;

    // Test 2: X places coin at position 0
    cout << "Test 2 - X places at 0: ";
    cout << (game.placeCoin(board, 0) ? "PASS" : "FAIL") << endl;

    // Test 3: Turn switches to O
    cout << "Test 3 - Turn switches to O: ";
    cout << (game.getPlayerPiece() == 'O' ? "PASS" : "FAIL") << endl;

    // Test 4: O places coin at position 4
    cout << "Test 4 - O places at 4: ";
    cout << (game.placeCoin(board, 4) ? "PASS" : "FAIL") << endl;

    // Test 5: X cannot place at occupied position 4
    cout << "Test 5 - Reject occupied position: ";
    cout << (!game.placeCoin(board, 4) ? "PASS" : "FAIL") << endl;

    // Test 6: Turn remains O after invalid placement
    // Test 6: Turn remains X after invalid placement
    cout << "Test 6 - Turn remains X: ";
    cout << (game.getPlayerPiece() == 'X' ? "PASS" : "FAIL") << endl;

    // Complete remaining placements
    game.placeCoin(board, 1); // O at 1
    game.placeCoin(board, 2); // X at 2
    game.placeCoin(board, 3); // O at 3
    game.placeCoin(board, 5); // X at 5

    // Test 7: Placement complete
    cout << "Test 7 - Placement complete: ";
    cout << (game.isPlacementComplete() ? "PASS" : "FAIL") << endl;

    // Test 8: No extra placements allowed
    cout << "Test 8 - Reject extra placement: ";
    cout << (!game.placeCoin(board, 6) ? "PASS" : "FAIL") << endl;

    cout << "\nFinal Board:\n";
    board.displayBoard();

    return 0;
}
