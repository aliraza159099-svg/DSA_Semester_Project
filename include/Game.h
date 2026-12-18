#ifndef GAME_H
#define GAME_H

#include "snake.h"
#include "food.h"
#include "GridGraph.h"

class Game
{
public:
    uint score = 0;
    Game();
    Snake snake;
    Food food;
    GridGraph gridGraph;
    std::vector<std::pair<int, int>> shortest_path;
    bool running;
    int state = 0;               // 0 = menu, 1 = playing, 2 = game over
    double move_interval = 0.6;  // seconds between snake moves
    void Draw();
    void Update();
    void Control();
    void CheckCollisionWithFood();
    void CheckCollisionWithEdges();
    void CheckCollisionWithTail();
    void GameOver();
    void Unload();
    void ShowShortestPath();
    void ComputeShortestPath(std::pair<int, int> &target);
    void StartGame(double interval);
};

#endif // GAME_H
