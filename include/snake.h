#ifndef H_SNAKE
#define H_SNAKE

#include "raylib.h"
#include "my_deque.h"
class Snake
{

public:
    Vector2 snake_direction;
    my_deque<Vector2> body;
    Snake();
    ~Snake();

    void Draw();
    void Update();
    void Control();
};
#endif