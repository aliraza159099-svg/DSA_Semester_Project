#include "./include/raylib.h"
#include "./include/raymath.h"
#include "./include/food.h"
#include "./include/globals.h"

// creating the food obj
Food::Food()
{
    //the random x, snd corrdidate of the food should be in the game window
    position = Vector2{(float)GetRandomValue(0, CELL_COUNT - 1), (float)GetRandomValue(0, CELL_COUNT - 1)};
    //loading the iamge of the food
    Image image = LoadImage("Graphics/food.png");
    //resize the image as per our cell size
    ImageResize(&image, CELL_SIZE, CELL_SIZE);
    //load the image as tecture
    texture = LoadTextureFromImage(image);
    //unloading the image
    UnloadImage(image);
    //false the addSegment
    addSegment = false;
}
// the food destructor
Food::~Food()
{
    UnloadTexture(texture);
}
//method to unload the food
void Food::unload()
{
    //if the texture has a valid id then the condition will execute
    if (texture.id > 0)
    {
        UnloadTexture(texture);
        texture = {0};
    }
}
// the draw method to draw the food object means the image in our case
void Food::draw()
{
    //this method draw the texture on the position we define
    DrawTexture(texture, position.x * CELL_SIZE, position.y * CELL_SIZE, WHITE);
}
// Checks if the generated cell overlaps any segment in my_deque by sanke obj
bool Food::ElementInDeque(Vector2 element, my_deque<Vector2>& snake)
{
    for (int i = 0; i < snake.counter; i++)
    {
        //check each box taken by the snake body to the generated position of the food its time complexity is O(N) through linear searching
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
    Vector2 pos;//it is to be return as the newly random position
    do
    {
        float x = GetRandomValue(0, CELL_COUNT - 1);//x position should be in the limit of the game
        float y = GetRandomValue(0, CELL_COUNT - 1);// same with the y
        pos = Vector2{x, y};// the newly generated position of he snake
    } while (ElementInDeque(pos, snake));//while its generation true keep generarting new position
    //if new position is found return the position 
    return pos;
}