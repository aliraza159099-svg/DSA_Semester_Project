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
    // this set up the window for the game as per our sizes defined in the globals.h file, named as Snake Game
    InitWindow(CELL_SIZE * CELL_COUNT, CELL_SIZE * CELL_COUNT, "Snake Game");
    SetTargetFPS(60); // sets the maximum frame rate for your game loop

    // Game obj
    Game game = Game();

    while (WindowShouldClose() == false) // the loop will run until escape is not pressed or window isn't closed
    {
        // starts the drawing
        BeginDrawing();
        // set the background to Black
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