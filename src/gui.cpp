
#include "raylib.h"
#include "board.h"
#include "game.h"
#include "graph.h"

int main()
{
    Board board;
    Graph graph;
    Game game;

    board.initializeBoard();
    graph.initializeGraph();
    game.initializePlayers();

    InitWindow(900, 760, "NODIX - The Four Corners Challenge");
    SetTargetFPS(60);

    const int positionsX[9] = {
        200, 450, 700,
        200, 450, 700,
        200, 450, 700
    };

    const int positionsY[9] = {
        120, 120, 120,
        370, 370, 370,
        620, 620, 620
    };

    int selectedPosition = -1;
    bool quitRequested = false;

    Rectangle undoButton   = { 170, 680, 130, 45 };
    Rectangle replayButton = { 350, 680, 130, 45 };
    Rectangle quitButton   = { 530, 680, 130, 45 };

    while (!WindowShouldClose() && !quitRequested)
    {
        Vector2 mouse = GetMousePosition();

        // Button handling
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
        {
            if (CheckCollisionPointRec(mouse, quitButton))
            {
                quitRequested = true;
            }
            else if (game.isGameOver() &&
                     CheckCollisionPointRec(mouse, replayButton))
            {
                board.initializeBoard();
                graph.initializeGraph();
                game.initializePlayers();

                selectedPosition = -1;
            }
            else if (!game.isGameOver() &&
                     CheckCollisionPointRec(mouse, undoButton))
            {
                if (game.undoLastMove(board))
                    selectedPosition = -1;
            }
            else if (!game.isGameOver())
            {
                int clickedPosition = -1;

                for (int i = 0; i < 9; i++)
                {
                    if (CheckCollisionPointCircle(
                        mouse,
                        Vector2{
                            (float)positionsX[i],
                            (float)positionsY[i]
                        },
                        28))
                    {
                        clickedPosition = i;
                        break;
                    }
                }

                if (clickedPosition != -1)
                {
                    if (!game.isPlacementComplete())
                    {
                        game.placeCoin(board, clickedPosition);
                    }
                    else
                    {
                        char currentPiece = game.getPlayerPiece();
                        char clickedPiece = board.getPosition(clickedPosition);

                        // Select current player's coin
                        if (selectedPosition == -1)
                        {
                            if (clickedPiece == currentPiece)
                            {
                                selectedPosition = clickedPosition;
                            }
                        }
                        else
                        {
                            // Click selected coin again to deselect
                            if (clickedPosition == selectedPosition)
                            {
                                selectedPosition = -1;
                            }
                            else
                            {
                                // Attempt movement
                                if (game.moveCoin(
                                    board,
                                    graph,
                                    selectedPosition,
                                    clickedPosition))
                                {
                                    selectedPosition = -1;
                                }
                                else if (clickedPiece == currentPiece)
                                {
                                    // Select another own coin
                                    selectedPosition = clickedPosition;
                                }
                            }
                        }
                    }
                }
            }
        }

        BeginDrawing();

        ClearBackground(Color{245, 242, 235, 255});

        DrawText("NODIX", 385, 30, 40, DARKGRAY);
        DrawText("THE FOUR CORNERS CHALLENGE",
                 270, 75, 20, GRAY);

        int left = 200;
        int right = 700;
        int top = 120;
        int bottom = 620;
        int centerX = 450;
        int centerY = 370;

        // Outer square
        DrawLineEx(
            Vector2{(float)left, (float)top},
            Vector2{(float)right, (float)top},
            5, DARKGRAY);

        DrawLineEx(
            Vector2{(float)right, (float)top},
            Vector2{(float)right, (float)bottom},
            5, DARKGRAY);

        DrawLineEx(
            Vector2{(float)right, (float)bottom},
            Vector2{(float)left, (float)bottom},
            5, DARKGRAY);

        DrawLineEx(
            Vector2{(float)left, (float)bottom},
            Vector2{(float)left, (float)top},
            5, DARKGRAY);

        // Center cross
        DrawLineEx(
            Vector2{(float)centerX, (float)top},
            Vector2{(float)centerX, (float)bottom},
            5, DARKGRAY);

        DrawLineEx(
            Vector2{(float)left, (float)centerY},
            Vector2{(float)right, (float)centerY},
            5, DARKGRAY);

        // Diagonals
        DrawLineEx(
            Vector2{(float)left, (float)top},
            Vector2{(float)right, (float)bottom},
            4, DARKGRAY);

        DrawLineEx(
            Vector2{(float)right, (float)top},
            Vector2{(float)left, (float)bottom},
            4, DARKGRAY);

        // Draw board positions and pieces
        for (int i = 0; i < 9; i++)
        {
            char piece = board.getPosition(i);

            if (i == selectedPosition)
            {
                DrawCircle(
                    positionsX[i],
                    positionsY[i],
                    32,
                    GOLD);
            }

            if (piece == 'X')
            {
                DrawCircle(
                    positionsX[i],
                    positionsY[i],
                    23,
                    RED);

                DrawText(
                    "X",
                    positionsX[i] - 12,
                    positionsY[i] - 17,
                    35,
                    WHITE);
            }
            else if (piece == 'O')
            {
                DrawCircle(
                    positionsX[i],
                    positionsY[i],
                    23,
                    BLUE);

                DrawText(
                    "O",
                    positionsX[i] - 13,
                    positionsY[i] - 17,
                    35,
                    WHITE);
            }
            else
            {
                DrawCircle(
                    positionsX[i],
                    positionsY[i],
                    12,
                    RED);

                DrawCircle(
                    positionsX[i],
                    positionsY[i],
                    5,
                    WHITE);
            }
        }

        // Status display
        if (game.isGameOver())
        {
            DrawText(
                TextFormat("PLAYER %c WINS!", game.getWinner()),
                350, 635, 28, GREEN);
        }
        else
        {
            DrawText(
                TextFormat("CURRENT PLAYER: %c",
                           game.getPlayerPiece()),
                330, 635, 25, DARKGRAY);

            if (!game.isPlacementComplete())
            {
                DrawText(
                    "Phase: Coin Placement",
                    350, 660, 18, GRAY);
            }
            else
            {
                DrawText(
                    "Phase: Coin Movement",
                    350, 660, 18, GRAY);
            }
        }

        // Undo button
        DrawRectangleRec(undoButton, DARKGREEN);
        DrawText("UNDO", 205, 692, 20, WHITE);

        // Replay button shown after game ends
        if (game.isGameOver())
        {
            DrawRectangleRec(replayButton, BLUE);
            DrawText("REPLAY", 370, 692, 20, WHITE);
        }

        // Quit button
        DrawRectangleRec(quitButton, MAROON);
        DrawText("QUIT", 570, 692, 20, WHITE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
