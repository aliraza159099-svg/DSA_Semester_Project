#ifndef H_FOOD
#define H_FOOD
#include "raylib.h"
#include "raymath.h"
#include "my_deque.h"
class Food
{
public:
    Vector2 position; //vector2 is a data structure use to store pair of data, best for points position
    Texture2D texture; //to convet the texture image of the food to 2D
    // the food constructor
    Food();
    // the food destructor
    ~Food();
    void unload();
    // the draw method to draw the food object
    void draw();
    bool addSegment; //for the growth of the snake
    //checking whether the position is occupied by the sanke or not
    bool ElementInDeque(Vector2 element, my_deque<Vector2>& snake);
    Vector2 GenerateRandomPos(my_deque<Vector2>& snake);
};

#endif