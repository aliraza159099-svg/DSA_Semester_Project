#ifndef GAME_H
#define GAME_H

#include "globals.h"
#include "raylib.h"
#include "raymath.h"
#include "snake.h"
#include "food.h"

class Game
{
public:
    Game();
    Snake snake;
    Food food;
    bool running;
    void Draw();
    void Update();
    void Control();
    void CheckCollisionWithFood();
    void CheckCollisionWithEdges();
    void CheckCollisionWithTail();
    void GameOver();
    void Unload();
};

#endif // GAME_H
