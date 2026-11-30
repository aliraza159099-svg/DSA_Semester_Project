#include "include/raylib.h"
#include "include/food.h"
#include "include/globals.h"
#include "include/snake.h"

double last_updated_time = 0;
double checkInterval(double interval)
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

    // Snake object
    Snake snake;

    // food object
    Food food;

    while (WindowShouldClose() == false) // the loop will run until escape is not pressed or window isn't closed
    {
        // starts the drawing
        BeginDrawing();

        ClearBackground(BLACK);

        snake.Draw();
        // Update the snake every 0.2 seconds so that it doesn't move too fast;
        if (checkInterval(0.2))
        {
            snake.Update();
        }
        snake.Control();

        EndDrawing();
    }
    // Unloading the food textures;
    food.unload();
    CloseWindow();
}
