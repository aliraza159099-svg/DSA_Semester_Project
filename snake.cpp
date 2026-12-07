#include "snake.h"
#include "globals.h"
#include <raylib.h>
#include <vector>
#include<deque>
// Default constructor for testing
Snake::Snake()
{
    // default direction of the snake is moving to the right
    snake_direction = {1, 0};
    body.insertFront(Vector2{6, 9});
    body.insertRear(Vector2{5, 9});
    body.insertRear(Vector2{4, 9});
    body.insertRear(Vector2{3, 9});
    body.insertRear(Vector2{2, 9});
}

void Snake::Draw()
{
    for (int i = 0; i < body.counter; i++)
    {
        float x = body[i].x;
        float y = body[i].y;
        float snake_body_size = CELL_SIZE;
        Rectangle segment_of_snake = Rectangle{x * snake_body_size, y * snake_body_size, snake_body_size, snake_body_size};
        DrawRectangleRounded(segment_of_snake,0.6,6,DARKGREEN);
    }
};
void Snake::Update() {
};

Snake::~Snake()
{
}
 void Snake::Control(){
    
 }