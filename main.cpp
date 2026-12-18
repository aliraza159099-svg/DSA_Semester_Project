#include "include/raylib.h"
#include "include/Game.h"
#include "include/globals.h"

double last_updated_time = 0;
bool checkInterval(double interval)
{

    double current_time = GetTime();
    if (current_time - last_updated_time >= interval)
    {
        last_updated_time = current_time;
        return true;
    }
    return false;
}

int main()
{

    InitWindow(CELL_SIZE * CELL_COUNT, CELL_SIZE * CELL_COUNT, "Snake Game");
    SetTargetFPS(60); // Set Fps to 60

    // Game obj
    Game game = Game();

    while (WindowShouldClose() == false) // the loop will run until escape is not pressed or window isn't closed
    {
        // starts the drawing
        BeginDrawing();
        ClearBackground(BLACK);
        if (checkInterval(game.move_interval))
        {
            game.Update();
        }
        game.Control();
        game.Draw();

        EndDrawing();
    }
    game.Unload();
    CloseWindow();
    return 0;
}