
#include "raylib.h"

int main()
{
    InitWindow(900, 700, "NODIX - The Four Corners Challenge");
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        BeginDrawing();

        ClearBackground(Color{245, 242, 235, 255});

        DrawText("NODIX", 385, 35, 40, DARKGRAY);

        // Board coordinates
        int left = 200;
        int right = 700;
        int top = 120;
        int bottom = 620;
        int centerX = 450;
        int centerY = 370;

        // Outer square
        DrawLineEx(
            Vector2{(float)left, (float)top},
            Vector2{(float)right, (float)top}, 5, DARKGRAY);

        DrawLineEx(
            Vector2{(float)right, (float)top},
            Vector2{(float)right, (float)bottom}, 5, DARKGRAY);

        DrawLineEx(
            Vector2{(float)right, (float)bottom},
            Vector2{(float)left, (float)bottom}, 5, DARKGRAY);

        DrawLineEx(
            Vector2{(float)left, (float)bottom},
            Vector2{(float)left, (float)top}, 5, DARKGRAY);

        // Center cross
        DrawLineEx(
            Vector2{(float)centerX, (float)top},
            Vector2{(float)centerX, (float)bottom}, 5, DARKGRAY);

        DrawLineEx(
            Vector2{(float)left, (float)centerY},
            Vector2{(float)right, (float)centerY}, 5, DARKGRAY);

        // Diagonals
        DrawLineEx(
            Vector2{(float)left, (float)top},
            Vector2{(float)right, (float)bottom}, 4, DARKGRAY);

        DrawLineEx(
            Vector2{(float)right, (float)top},
            Vector2{(float)left, (float)bottom}, 4, DARKGRAY);

        // Nine positions
        int positionsX[9] = {
            200, 450, 700,
            200, 450, 700,
            200, 450, 700
        };

        int positionsY[9] = {
            120, 120, 120,
            370, 370, 370,
            620, 620, 620
        };

        for (int i = 0; i < 9; i++)
        {
            DrawCircle(positionsX[i], positionsY[i], 12, RED);
            DrawCircle(positionsX[i], positionsY[i], 5, WHITE);
        }

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
