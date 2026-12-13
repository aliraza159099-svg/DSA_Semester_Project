#ifndef GAME_H
#define GAME_H

#include "snake.h"
#include "food.h"
#include "GridGraph.h"

class Game
{
public:
    Game();
    Snake snake;
    Food food;
    GridGraph gridGraph;
    std::vector<std::pair<int, int>> shortest_path;
    bool running;
    void Draw();
    void Update();
    void Control();
    void CheckCollisionWithFood();
    void CheckCollisionWithEdges();
    void CheckCollisionWithTail();
    void GameOver();
    void Unload();
    void ShowShortestPath();
};

#endif // GAME_H
