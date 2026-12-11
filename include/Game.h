#ifndef GAME_H
#define GAME_H

#include "raylib.h"
#include "raymath.h"
#include "snake.h"
#include "food.h"

class Game
{
public:
    Snake snake;
    Food food;

    void Draw();
    void Update();
    void Control();
    void CheckCollisionWithFood();
    void Unload();
};

#endif // GAME_H
