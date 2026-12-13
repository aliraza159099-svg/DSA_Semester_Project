#include "Game.h"
#include <iostream>
Game::Game()
{
    running = true;
}
void Game::Draw()
{
    food.draw();
    snake.Draw();
}

void Game::Update()
{
    // the game will only update if its running
    if (running)
    {
        // If the AI is turned for snake
        if (snake.AI)
        {
            snake.snake_direction.x = this->shortest_path[1].first - snake.body.getFront().x;
            snake.snake_direction.y = this->shortest_path[1].second - snake.body.getFront().y;
        }

        snake.Update();
        CheckCollisionWithFood();
        CheckCollisionWithEdges();
        CheckCollisionWithTail();
    }
    // if not running go to the control
    Control();
}

void Game::Control()
{
    snake.Control();
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_RIGHT))
    {
        running = true;
    }
}

void Game::CheckCollisionWithFood()
{
    // if the position of the sanke head and the food lies in the same grid box update the sanke and the food
    // Vector2Equals returns 0 if the osition are same for the sanke head and the food
    if (Vector2Equals(snake.body[0], food.position))
    {
        food.position = food.GenerateRandomPos(snake.body);
        snake.addSegment = true;
    }
}
// checking with the collision with the walls
void Game::CheckCollisionWithEdges()
{
    if (snake.body[0].x == CELL_COUNT || snake.body[0].x == -1)
    {
        GameOver();
    }
    if (snake.body[0].y == CELL_COUNT || snake.body[0].y == -1)
    {
        GameOver();
    }
}
// Game over function implementation
void Game::GameOver()
{
    snake.Reset();
    food.position = food.GenerateRandomPos(snake.body);
    running = false;
}
// Implementation of CheckColision with Tail
void Game::CheckCollisionWithTail()
{
    for (int i = 1; i < snake.body.counter; i++)
    {
        if (Vector2Equals(snake.body.getFront(), snake.body[i]))
        {
            GameOver();
            break;
        }
    }
}
void Game::ShowShortestPath()
{

    std::pair<int, int> snake_position(snake.body.getFront().x, snake.body.getFront().y);
    std::pair<int, int> food_position(food.position.x, food.position.y);

    this->shortest_path = gridGraph.BFS(snake, food_position);

    for (auto pair : shortest_path)
    {
        DrawCircle(pair.first * CELL_SIZE + CELL_SIZE / 2, pair.second * CELL_SIZE + CELL_SIZE / 2, 3, GOLD);
    }
}

void Game::Unload()
{
    food.unload(); // Unloads food texture when game closes
}
