
#include <iostream>
#include "board.h"
#include "graph.h"
#include "game.h"
#include <limits>

using namespace std;

bool getPositionInput(int& position)
{
    if (cin >> position)
        return true;

    cout << "Invalid input! Please enter a number.\n";

    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    return false;
}

int main()
{
    Board gameBoard;
    Graph gameGraph;
    Game game;

    gameBoard.initializeBoard();
    gameGraph.initializeGraph();
    game.initializePlayers();

    cout << "===== WELCOME TO NODIX =====\n\n";

    cout << "Board Positions:\n";
    gameBoard.displayPositions();

    cout << "\nStarting Placement Phase!\n";

    // Placement Phase
    while (!game.isPlacementComplete() && !game.isGameOver())
    {
        cout << "\n";
        game.displayCurrentPlayer();

        int position;

        cout << "Enter position (0-8): ";

        if (!getPositionInput(position))
            continue;
        if (game.placeCoin(gameBoard, position))
        {
            cout << "\nCoin placed successfully!\n";
        }
        else
        {
            cout << "\nInvalid move! Try again.\n";
        }

        gameBoard.displayBoard();

        if (game.isGameOver())
        {
            cout << "\nPlayer " << game.getWinner()
                 << " wins!\n";
        }
    }

    // Movement Phase
    cout << "\n===== MOVEMENT PHASE =====\n";

    while (!game.isGameOver())
    {
        game.displayCurrentPlayer();

        int from, to;

        cout << "Select your coin position: ";

        if (!getPositionInput(from))
            continue;

        cout << "Enter destination position: ";

        if (!getPositionInput(to))
            continue;

        if (game.moveCoin(gameBoard, gameGraph, from, to))
        {
            cout << "\nCoin moved successfully!\n";
        }
        else
        {
            cout << "\nInvalid move! Try again.\n";
        }

        gameBoard.displayBoard();

        if (game.isGameOver())
        {
            cout << "\nPlayer " << game.getWinner()
                 << " wins NODIX!\n";
        }
    }

    return 0;
}
