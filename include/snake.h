#ifndef H_SNAKE
#define H_SNAKE

#include "raylib.h"
#include "my_deque.h"
class Snake
{

public:
    Vector2 snake_direction;
    my_deque<Vector2> body;
    bool AI;
    bool show_shortest_path;
    Snake();
    ~Snake();
    bool addSegment;
    void Draw();
    void Update();
    void Control();
    void Reset();
};
#endif