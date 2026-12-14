
#include <iostream>
#include "board.h"
#include "graph.h"
#include "game.h"

using namespace std;

int main()
{
    Game game;
    game.initializePlayers();

    cout << "===== NODIX WINNING CONDITION TESTING =====\n\n";

    // All 8 winning combinations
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

    // Test all winning lines for X and O
    for (int i = 0; i < 8; i++)
    {
        Board boardX;
        boardX.initializeBoard();

        for (int j = 0; j < 3; j++)
            boardX.placePiece(winningLines[i][j], 'X');

        cout << "Test " << (i + 1)
             << " - X winning line " << (i + 1) << ": "
             << (game.checkWinner(boardX) == 'X' ? "PASS" : "FAIL")
             << endl;

        Board boardO;
        boardO.initializeBoard();

        for (int j = 0; j < 3; j++)
            boardO.placePiece(winningLines[i][j], 'O');

        cout << "Test " << (i + 9)
             << " - O winning line " << (i + 1) << ": "
             << (game.checkWinner(boardO) == 'O' ? "PASS" : "FAIL")
             << endl;
    }

    // Test no winner
    Board emptyBoard;
    emptyBoard.initializeBoard();

    cout << "\nTest 17 - No winner: "
         << (game.checkWinner(emptyBoard) == '-' ? "PASS" : "FAIL")
         << endl;


    // Test X wins during placement
    Board board1;
    board1.initializeBoard();

    Game game1;
    game1.initializePlayers();

    game1.placeCoin(board1, 0); // X
    game1.placeCoin(board1, 3); // O
    game1.placeCoin(board1, 1); // X
    game1.placeCoin(board1, 4); // O
    game1.placeCoin(board1, 2); // X wins

    cout << "Test 18 - X wins during placement: "
         << (game1.getWinner() == 'X' ? "PASS" : "FAIL")
         << endl;

    cout << "Test 19 - Game ends after X wins: "
         << (game1.isGameOver() ? "PASS" : "FAIL")
         << endl;

    cout << "Test 20 - Reject placement after winning: "
         << (!game1.placeCoin(board1, 6) ? "PASS" : "FAIL")
         << endl;


    // Test O wins during placement
    Board board2;
    board2.initializeBoard();

    Game game2;
    game2.initializePlayers();

    game2.placeCoin(board2, 0); // X
    game2.placeCoin(board2, 1); // O
    game2.placeCoin(board2, 2); // X
    game2.placeCoin(board2, 4); // O
    game2.placeCoin(board2, 5); // X
    game2.placeCoin(board2, 7); // O wins

    cout << "Test 21 - O wins during placement: "
         << (game2.getWinner() == 'O' ? "PASS" : "FAIL")
         << endl;


    // Test winning through movement
    Board board3;
    board3.initializeBoard();

    Graph graph;
    graph.initializeGraph();

    Game game3;
    game3.initializePlayers();

    game3.placeCoin(board3, 0); // X
    game3.placeCoin(board3, 1); // O
    game3.placeCoin(board3, 4); // X
    game3.placeCoin(board3, 3); // O
    game3.placeCoin(board3, 5); // X
    game3.placeCoin(board3, 6); // O

    // X moves from 5 to 8 and completes diagonal 0-4-8
    bool moved = game3.moveCoin(board3, graph, 5, 8);

    cout << "Test 22 - Winning through movement: "
         << (moved && game3.getWinner() == 'X' ? "PASS" : "FAIL")
         << endl;

    cout << "\n===== TESTING COMPLETED =====\n";

    return 0;
}
