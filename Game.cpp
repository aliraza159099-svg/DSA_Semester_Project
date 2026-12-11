#include "Game.h"
Game::Game(){
    running = true;
}
void Game::Draw()
{
    food.draw();
    snake.Draw();
}

void Game::Update()
{
    //the game will only update if its running
    if(running){
        snake.Update();
        CheckCollisionWithFood();
        CheckCollisionWithEdges();
        CheckCollisionWithTail();
    }
    //if not running go to the control 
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
    //Vector2Equals returns 0 if the osition are same for the sanke head and the food
    if (Vector2Equals(snake.body[0], food.position))
    {
        food.position = food.GenerateRandomPos(snake.body);
        snake.addSegment = true;
    }
}
//checking with the collision with the walls
void Game::CheckCollisionWithEdges(){
    if(snake.body[0].x == CELL_COUNT || snake.body[0].x == -1){
        GameOver();
    }
    if(snake.body[0].y == CELL_COUNT || snake.body[0].y == -1){
        GameOver();
    }
}
//Game over function implementation
void Game::GameOver(){
    snake.Reset();
    food.position = food.GenerateRandomPos(snake.body);
    running = false;
}
//Implementation of CheckColision WIth Tail
void Game::CheckCollisionWithTail()
{
    for (int i = 1; i < snake.body.counter; i++)
    {
        if (Vector2Equals(snake.body[0], snake.body[i]))
        {
            GameOver();
            break;
        }
    }
}

void Game::Unload()
{
    food.unload(); // Unloads food texture when game closes
}
