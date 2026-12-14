
#include <iostream>
#include "board.h"
#include "graph.h"
#include "game.h"

using namespace std;

int main()
{
    Board board;
    Graph graph;
    Game game;

    board.initializeBoard();
    graph.initializeGraph();
    game.initializePlayers();

    cout << "===== NODIX GAME MOVEMENT TESTING =====\n\n";

    // Test 1: Movement before placement completion
    cout << "Test 1 - Reject movement before placement: ";
    cout << (!game.moveCoin(board, graph, 0, 1) ? "PASS" : "FAIL") << endl;

    // Complete placement phase
    game.placeCoin(board, 0); // X
    game.placeCoin(board, 1); // O
    game.placeCoin(board, 2); // X
    game.placeCoin(board, 3); // O
    game.placeCoin(board, 5); // X
    game.placeCoin(board, 6); // O

    // Test 2: Placement completed
    cout << "Test 2 - Placement complete: ";
    cout << (game.isPlacementComplete() ? "PASS" : "FAIL") << endl;

    // Test 3: Valid connected movement
    cout << "Test 3 - Valid movement (5 to 8): ";
    cout << (game.moveCoin(board, graph, 5, 8) ? "PASS" : "FAIL") << endl;

    // Test 4: Turn switches after successful movement
    cout << "Test 4 - Turn switches to O: ";
    cout << (game.getPlayerPiece() == 'O' ? "PASS" : "FAIL") << endl;

    // Test 5: Reject disconnected movement
    cout << "Test 5 - Reject disconnected movement (1 to 7): ";
    cout << (!game.moveCoin(board, graph, 1, 7) ? "PASS" : "FAIL") << endl;

    // Test 6: Turn remains O after invalid movement
    cout << "Test 6 - Turn remains O: ";
    cout << (game.getPlayerPiece() == 'O' ? "PASS" : "FAIL") << endl;

    // Test 7: Reject opponent's coin
    cout << "Test 7 - Reject opponent's coin: ";
    cout << (!game.moveCoin(board, graph, 0, 4) ? "PASS" : "FAIL") << endl;

    // Test 8: Reject occupied destination
    cout << "Test 8 - Reject occupied destination: ";
    cout << (!game.moveCoin(board, graph, 2, 1) ? "PASS" : "FAIL") << endl;

    // Test 9: Reject invalid source position
    cout << "Test 9 - Reject invalid source (-1): ";
    cout << (!game.moveCoin(board, graph, -1, 4) ? "PASS" : "FAIL") << endl;

    // Test 10: Reject invalid destination position
    cout << "Test 10 - Reject invalid destination (9): ";
    cout << (!game.moveCoin(board, graph, 1, 9) ? "PASS" : "FAIL") << endl;

    // Test 11: Reject moving to the same position
    cout << "Test 11 - Reject same position (1 to 1): ";
    cout << (!game.moveCoin(board, graph, 1, 1) ? "PASS" : "FAIL") << endl;

    // Test 12: Board remains unchanged after invalid move
    cout << "Test 12 - Board unchanged after invalid move: ";
    cout << (board.getPosition(1) == 'O' &&
         board.getPosition(4) == '-' ? "PASS" : "FAIL") << endl;

    cout << "\nFinal Board:\n";
    board.displayBoard();

    return 0;
}
