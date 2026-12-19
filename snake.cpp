#include "snake.h"
#include "globals.h"
#include <raylib.h>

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
        float snake_segment = CELL_SIZE;
        Rectangle segment_of_snake = Rectangle{x * snake_segment, y * snake_segment, snake_segment, snake_segment};
        //making a riunded rectangle
        DrawRectangleRounded(segment_of_snake, 0.5, 6, DARKGREEN);
    }
};

void Snake::Update()
{

    //the new segment is added to the sanke in the direction in which its moving
    Vector2 new_front = {body[0].x + snake_direction.x, body[0].y + snake_direction.y};

    body.insertFront(new_front);
    //if the sanke has eaten the food then rear will not delete and the size increase by one segment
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
    //if the Key_up is pressed and the sanke is not moving up the sanke's direction can cahange to up
    if (IsKeyDown(KEY_UP) && snake_direction.y != 1)
    {
        snake_direction = {0, -1};
    }
    //if the Key_down is pressed and the sanke is not moving down the sanke's direction can change to down
    else if (IsKeyDown(KEY_DOWN) && snake_direction.y != -1)
    {
        snake_direction = {0, 1};
    }
    //if the Key_left is pressed and the sanke is not moving left the sanke's direction can cahange to left
    else if (IsKeyDown(KEY_LEFT) && snake_direction.x != 1)
    {
        snake_direction = {-1, 0};
    }
    //if the Key_right is pressed and the sanke is not moving right the sanke's direction can change to right
    else if (IsKeyDown(KEY_RIGHT) && snake_direction.x != -1)
    {
        snake_direction = {1, 0};
    }

    // Toggling  ai mode with A
    if (IsKeyPressed(KEY_A))
    {
        this->AI = !AI;
    }
    // Toogling hint for shortest path with H
    if (IsKeyPressed(KEY_H))
    {
        this->show_shortest_path = !show_shortest_path;
    }
}
// snake reset method and bring the snake to its initial stage
void Snake::Reset()
{
    // berfore insering the new positions remove the already having segments of snake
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
