#include "snake.h"
#include "globals.h"
#include <raylib.h>

#include <deque>
// Default constructor for testing
Snake::Snake()
{
    // default direction of the snake is moving to the right
    snake_direction = {1, 0};
    body.insertFront(Vector2{6, 9});
}

void Snake::Draw()
{
    for (int i = 0; i < body.counter; i++)
    {
        float x = body[i].x;
        float y = body[i].y;
        float snake_body_size = CELL_SIZE;
        Rectangle segment_of_snake = Rectangle{x * snake_body_size, y * snake_body_size, snake_body_size, snake_body_size};
        DrawRectangleRounded(segment_of_snake, 0.2, 6, DARKGREEN);
    }
};

void Snake::Update()
{

    Vector2 new_front = {body[0].x + snake_direction.x, body[0].y + snake_direction.y};

    body.insertFront(new_front);
    if (addSegment == true)
    {
        addSegment = false;
    }
    else
    {
        body.deleteRear();
    }
};

// Updates the snake's movement direction based on keyboard input,
// preventing 180-degree reversals into its own body mean if the snake is moving right we can't move it left and vice versa
void Snake::Control()
{
    if (IsKeyDown(KEY_UP) && snake_direction.y != 1)
    {
        snake_direction = {0, -1};
    }
    else if (IsKeyDown(KEY_DOWN) && snake_direction.y != -1)
    {
        snake_direction = {0, 1};
    }
    else if (IsKeyDown(KEY_LEFT) && snake_direction.x != 1)
    {
        snake_direction = {-1, 0};
    }
    else if (IsKeyDown(KEY_RIGHT) && snake_direction.x != -1)
    {
        snake_direction = {1, 0};
    }

    // Turning on ai with A
    if (IsKeyPressed(KEY_A))
    {
        this->AI = !AI;
    }
    // Turning on hint for shortest path with H
    if (IsKeyPressed(KEY_H))
    {
        this->show_shortest_path = !show_shortest_path;
    }
}
// snake reset method
void Snake::Reset()
{
    // brfore insering the new positions remove the already having grids of snake
    while (body.counter > 0)
    {
        body.deleteRear();
    }
    body.insertFront(Vector2{6, 9});
    snake_direction = {1, 0};
}

Snake::~Snake()
{
}
