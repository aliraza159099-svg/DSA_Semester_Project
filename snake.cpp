#include "snake.h"
#include "globals.h"

// Default constructor for testing
Snake::Snake()
{
    // default direction of the snake is moving to the right
    snake_direction = {1, 0};
    body.insertFront(Vector2{6, 9});
    body.insertRear(Vector2{5, 9});
}

void Snake::Draw()
{
    for (int i = 0; i < body.counter; i++)
    {
        float x = body[i].x;
        float y = body[i].y;
        float snake_body_size = CELL_SIZE;
        Rectangle segment_of_snake = Rectangle{x * snake_body_size, y * snake_body_size, snake_body_size, snake_body_size};
        DrawRectangle(segment_of_snake.x, segment_of_snake.y, segment_of_snake.width, segment_of_snake.height, WHITE);
    }
};
void Snake::Update()
{
    body.deleteRear();
    // New front will be in the direction of the snake;
    Vector2 new_front = {body[0].x + snake_direction.x, body[0].y + snake_direction.y};
    body.insertFront(new_front);
};

void Snake::Control()
{
    if (IsKeyDown(KEY_UP))
    {
        snake_direction = {0, -1};
    }
    else if (IsKeyDown(KEY_DOWN))
    {
        snake_direction = {0, 1};
    }
    else if (IsKeyDown(KEY_LEFT))
    {
        snake_direction = {-1, 0};
    }
    else if (IsKeyDown(KEY_RIGHT))
    {
        snake_direction = {1, 0};
    }
}

Snake::~Snake()
{
}