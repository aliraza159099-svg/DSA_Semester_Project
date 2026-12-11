#include "./include/raylib.h"
#include "./include/raymath.h"
#include "./include/food.h"
#include "./include/globals.h"

// creating the food obj
Food::Food()
{
    position = Vector2{(float)GetRandomValue(0, CELL_COUNT - 1), (float)GetRandomValue(0, CELL_COUNT - 1)};
    Image image = LoadImage("Graphics/food.png");
    ImageResize(&image, CELL_SIZE, CELL_SIZE);
    texture = LoadTextureFromImage(image);
    UnloadImage(image);
    addSegment = false;
}
// the food destructor
Food::~Food()
{
    UnloadTexture(texture);
}
void Food::unload()
{
    if (texture.id > 0)
    {
        UnloadTexture(texture);
        texture = {0};
    }
}
// the draw method to draw the food object
void Food::draw()
{
    DrawTexture(texture, position.x * CELL_SIZE, position.y * CELL_SIZE, WHITE);
}
// Checks if the generated cell overlaps any segment in my_deque
bool Food::ElementInDeque(Vector2 element, my_deque<Vector2>& snake)
{
    for (int i = 0; i < snake.counter; i++)
    {
        //check each box taken by the snake body to the generated position of the food
        if (Vector2Equals(snake[i], element))
        {
            //if its already taken return true
            return true;
        }
    }
    return false;
}

// Keeps generating coordinates until a cell outside the snake is found
Vector2 Food::GenerateRandomPos(my_deque<Vector2>& snake)
{
    Vector2 pos;
    do
    {
        float x = GetRandomValue(0, CELL_COUNT - 1);//x position should be in the limit of the game
        float y = GetRandomValue(0, CELL_COUNT - 1);// same with the y
        pos = Vector2{x, y};// the newly generated position of he snake
    } while (ElementInDeque(pos, snake));//while its generation true keep generarting new position
    //if new position is found return the position
    return pos;
}