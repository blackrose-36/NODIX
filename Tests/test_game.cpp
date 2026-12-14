
#include <iostream>
#include "game.h"

using namespace std;

int main()
{
    Game game;

    // Initialize players
    game.initializePlayers();

    cout << "===== NODIX GAME MODULE TESTING =====\n\n";

    // Test 1: Initial player
    cout << "Test 1 - Initial Player: ";
    cout << (game.getPlayerPiece() == 'X' ? "PASS" : "FAIL") << endl;

    // Test 2: Display current player
    cout << "\nTest 2 - Display Current Player:\n";
    game.displayCurrentPlayer();

    // Test 3: Switch X to O
    game.switchTurn();

    cout << "\nTest 3 - Switch X to O: ";
    cout << (game.getPlayerPiece() == 'O' ? "PASS" : "FAIL") << endl;

    // Test 4: Switch O to X
    game.switchTurn();

    cout << "Test 4 - Switch O to X: ";
    cout << (game.getPlayerPiece() == 'X' ? "PASS" : "FAIL") << endl;

    // Test 5: Display after switching
    cout << "\nTest 5 - Display After Switching:\n";
    game.displayCurrentPlayer();

    return 0;
}
