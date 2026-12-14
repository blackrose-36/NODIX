
#include <iostream>
#include "board.h"
#include "graph.h"
#include "game.h"
#include <limits>
#include <string>
#include <cctype>

using namespace std;

bool getPositionInput(int& position, char& command)
{
    string input;
    cin >> input;

    command = '\0';

    if (input.length() == 1)
    {
        char ch = toupper(input[0]);

        if (ch == 'H' || ch == 'Q')
        {
            command = ch;
            return false;
        }
    }

    try
    {
        size_t pos;
        position = stoi(input, &pos);

        if (pos == input.length())
            return true;
    }
    catch (...)
    {
        // Invalid input
    }

    cout << "Invalid input! Enter 0-8 or U, H, Q.\n";
    return false;
}
bool askUndo()
{
    char choice;

    while (true)
    {
        cout << "Undo your move? (Y/N): ";
        cin >> choice;

        choice = toupper(choice);

        if (choice == 'Y')
            return true;

        if (choice == 'N')
            return false;

        cout << "Invalid choice! Enter Y or N.\n";
    }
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
        char command;

        cout << "Invalid input! Enter 0-8, H, or Q.\n";

        if (!getPositionInput(position, command))
        {
            if (command == 'U')
            {
                if (game.undoLastMove(gameBoard))
                    cout << "\nLast move undone!\n";
                else
                    cout << "\nNo move available to undo!\n";

                gameBoard.displayBoard();
            }
            else if (command == 'H')
            {
                game.displayMoveHistory();
            }
            else if (command == 'Q')
            {
                cout << "\nThanks for playing NODIX!\n";
                return 0;
            }

            continue;
        }
        if (game.placeCoin(gameBoard, position))
        {
            cout << "\nCoin placed successfully!\n";

            if (askUndo())
            {
                if (game.undoLastMove(gameBoard))
                {
                    cout << "\nMove undone! Try again.\n";
                    gameBoard.displayBoard();
                    continue;
                }
                else
                {
                    cout << "\nUndo is not available!\n";
                }
            }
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
        char command;

        cout << "Select your coin position (0-8) or command (U/H/Q): ";

        if (!getPositionInput(from, command))
        {
            if (command == 'U')
            {
                if (game.undoLastMove(gameBoard))
                    cout << "\nLast move undone!\n";
                else
                    cout << "\nNo move available to undo!\n";

                gameBoard.displayBoard();
            }
            else if (command == 'H')
            {
                game.displayMoveHistory();
            }
            else if (command == 'Q')
            {
                cout << "\nThanks for playing NODIX!\n";
                return 0;
            }

            continue;
        }

        cout << "Enter destination position: ";

        if (!getPositionInput(to, command))
        {
            if (command == 'U')
            {
                if (game.undoLastMove(gameBoard))
                    cout << "\nLast move undone!\n";
                else
                    cout << "\nNo move available to undo!\n";

                gameBoard.displayBoard();
            }
            else if (command == 'H')
            {
                game.displayMoveHistory();
            }
            else if (command == 'Q')
            {
                cout << "\nThanks for playing NODIX!\n";
                return 0;
            }

            continue;
        }
        if (game.moveCoin(gameBoard, gameGraph, from, to))
        {
            cout << "\nCoin moved successfully!\n";

            if (askUndo())
            {
                if (game.undoLastMove(gameBoard))
                {
                    cout << "\nMove undone! Try again.\n";
                    gameBoard.displayBoard();
                    continue;
                }
                else
                {
                    cout << "\nUndo is not available!\n";
                }
            }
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
