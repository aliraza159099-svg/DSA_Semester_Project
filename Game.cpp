#include "Game.h"

void Game::Draw()
{
    food.draw();
    snake.Draw();
}

void Game::Update()
{
    snake.Update();
    CheckCollisionWithFood();
}

void Game::Control()
{
    snake.Control();
}

void Game::CheckCollisionWithFood()
{
    // if the position of the sanke head and the food lies in the same grid box update the sanke and the food
    //Vector2Equals returns 0 if the osition are same for the sanke head and the food
    if (Vector2Equals(snake.body[0], food.position))
    {
        food.position = food.GenerateRandomPos(snake.body);
    }
}

void Game::Unload()
{
    food.unload(); // Unloads food texture when game closes
}
