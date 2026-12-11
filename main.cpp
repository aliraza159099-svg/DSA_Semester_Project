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

    //Game obj 
    Game game = Game();

    while (WindowShouldClose() == false) // the loop will run until escape is not pressed or window isn't closed
    {
        // starts the drawing
        BeginDrawing();
        ClearBackground(BLACK);
        // Update the snake every 0.2 seconds so that it doesn't move too fast;
        if (checkInterval(0.2))
        {
            game.Update();
        }
        game.snake.Control();
        game.Draw();
        EndDrawing();
    }
    // Unloading the food textures;
}