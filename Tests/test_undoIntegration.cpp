
#include <iostream>
#include <sstream>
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

    cout << "===== NODIX UNDO INTEGRATION TESTING =====\n\n";

    // Test 1: Undo when no moves exist
    cout << "Test 1 - Reject undo on empty game: ";
    cout << (!game.undoLastMove(board) ? "PASS" : "FAIL") << endl;


    // Test 2: Undo placement
    game.placeCoin(board, 0);

    bool result = game.undoLastMove(board);

    cout << "Test 2 - Undo placement: ";
    cout << (result &&
             board.getPosition(0) == '-' &&
             game.getPlayerPiece() == 'X'
             ? "PASS" : "FAIL") << endl;


    // Test 3: Restore coin count after undo
    game.placeCoin(board, 0);

    game.placeCoin(board, 4);

    result = game.undoLastMove(board);

    // O should be able to place again because its previous
    // placement was undone.
    bool countRestored = game.placeCoin(board, 4);

    cout << "Test 3 - Restore coin count: ";
    cout << (result && countRestored ? "PASS" : "FAIL") << endl;


    // Test 4: Restore player turn
    cout << "Test 4 - Restore player turn: ";
    cout << (game.getPlayerPiece() == 'X' ? "PASS" : "FAIL") << endl;


    // Reset game for movement tests
    board.initializeBoard();
    game.initializePlayers();

    // Complete placement phase without winning
    game.placeCoin(board, 0); // X
    game.placeCoin(board, 1); // O
    game.placeCoin(board, 2); // X
    game.placeCoin(board, 3); // O
    game.placeCoin(board, 5); // X
    game.placeCoin(board, 6); // O


    // Test 5: Undo movement
    result = game.moveCoin(board, graph, 0, 4);

    bool undoneMovement = game.undoLastMove(board);

    cout << "Test 5 - Undo movement: ";
    cout << (result &&
             undoneMovement &&
             board.getPosition(0) == 'X' &&
             board.getPosition(4) == '-'
             ? "PASS" : "FAIL") << endl;


    // Test 6: Restore turn after movement undo
    cout << "Test 6 - Restore turn after movement: ";
    cout << (game.getPlayerPiece() == 'X' ? "PASS" : "FAIL") << endl;


    // Reset for winning move test
    board.initializeBoard();
    game.initializePlayers();

    game.placeCoin(board, 0); // X
    game.placeCoin(board, 3); // O
    game.placeCoin(board, 1); // X
    game.placeCoin(board, 4); // O


    // Test 7: Undo a winning placement
    result = game.placeCoin(board, 2);

    bool wasWinner = game.isGameOver();

    bool undoneWinningMove = game.undoLastMove(board);

    cout << "Test 7 - Undo winning move: ";
    cout << (result &&
             wasWinner &&
             undoneWinningMove &&
             !game.isGameOver() &&
             board.getPosition(2) == '-'
             ? "PASS" : "FAIL") << endl;


    // Test 8: Restore player after winning move undo
    cout << "Test 8 - Restore turn after winning move undo: ";
    cout << (game.getPlayerPiece() == 'X' ? "PASS" : "FAIL") << endl;


    // Test 9: History should remove the undone winning move
    ostringstream output;
    streambuf* oldBuffer = cout.rdbuf(output.rdbuf());

    game.displayMoveHistory();

    cout.rdbuf(oldBuffer);

    cout << "Test 9 - Remove undone move from history: ";
    cout << (output.str().find("Player X placed coin at position 2")
             == string::npos ? "PASS" : "FAIL") << endl;


    cout << "\n===== TESTING COMPLETED =====\n";

    return 0;
}
