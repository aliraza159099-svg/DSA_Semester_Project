#ifndef H_SNAKE
#define H_SNAKE

#include "raylib.h"
#include "my_deque.h"
class Snake
{

public:
    Vector2 snake_direction;
    my_deque<Vector2> body;
    bool AI = false;
    bool show_shortest_path = false;
    bool addSegment = false;
    Snake();
    ~Snake();
    void Draw();
    void Update();
    void Control();
    void Reset();
};
#endif