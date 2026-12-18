#include "Game.h"
#include <iostream>
Game::Game()
{
    running = false;
}
void Game::Draw()
{
    food.draw();
    // show the shortest path if the hint is turned on
    if (this->snake.show_shortest_path)
    {
        this->ShowShortestPath();
    }
    snake.Draw();

    // Score
    DrawText(TextFormat("Score: %u", score), 10, 8, 24, WHITE);

    // Start menu if the game is not started yet
    if (state == 0)
    {
        DrawRectangle(0, 0, 600, 600, Fade(BLACK, 0.65f));
        DrawText("SNAKE GAME", 150, 90, 50, GREEN);
        DrawText("Select Level", 200, 190, 30, WHITE);
        DrawText("1 - Slow", 230, 245, 25, YELLOW);
        DrawText("2 - Medium", 230, 285, 25, YELLOW);
        DrawText("3 - High", 230, 325, 25, YELLOW);
        DrawText(snake.AI ? "Press A for AI  [OFF]" : "Press A for AI  [ON]", 180, 410, 25, WHITE);
        DrawText(snake.show_shortest_path ? "Press H for shortest path  [ON]" : "Press H for shortest path  [OFF]", 120, 450, 25, WHITE);
    }

    // Game over
    if (state == 2)
    {
        DrawRectangle(0, 0, 600, 600, Fade(BLACK, 0.75f));
        DrawText("GAME OVER", 140, 220, 60, RED);
        DrawText(TextFormat("Score: %u", score), 225, 300, 30, WHITE);
        DrawText("Press ENTER for menu", 170, 360, 25, GRAY);
    }
}

void Game::Update()
{
    // the game will only update if its running
    if (running)
    {
        // Computing the shortest path every time
        std::pair<int, int> target = {food.position.x, food.position.y};
        this->ComputeShortestPath(target);

        //  If the AI is turned on for snake

        if (snake.AI && this->shortest_path.size() >= 2)
        {
            this->snake.snake_direction.x = this->shortest_path[1].first - snake.body.getFront().x;
            this->snake.snake_direction.y = this->shortest_path[1].second - snake.body.getFront().y;
        }

        snake.Update();
        CheckCollisionWithFood();
        CheckCollisionWithEdges();
        CheckCollisionWithTail();
    }
}

void Game::Control()
{
    if (state == 0) // menu
    {
        if (IsKeyPressed(KEY_ONE))
            StartGame(0.5); // slow
        if (IsKeyPressed(KEY_TWO))
            StartGame(0.3); // medium
        if (IsKeyPressed(KEY_THREE))
            StartGame(0.1); // high
        //if A is preesed the bool value of Sanke Ai reverse
        if (IsKeyPressed(KEY_A))
            snake.AI = !snake.AI;
            //if the H is presssed then the bool for shortest path will reverse
        if (IsKeyPressed(KEY_H))
            snake.show_shortest_path = !snake.show_shortest_path;
    }
    else if (state == 1) // playing
    {
        snake.Control();
    }
    else if (IsKeyPressed(KEY_ENTER)) // game over -> back to menu
    {
        state = 0;
    }
}

void Game::CheckCollisionWithFood()
{
    // if the position of the sanke head and the food lies in the same grid box update the sanke and the food
    // Vector2Equals returns 0 if the osition are same for the sanke head and the food
    if (Vector2Equals(snake.body[0], food.position))
    {
        this->score += 5;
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
    running = false;
    state = 2;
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
void Game::ComputeShortestPath(std::pair<int, int> &target)
{
    std::pair<int, int> snake_position(snake.body.getFront().x, snake.body.getFront().y);

    this->shortest_path = gridGraph.BFS(snake, target);
}
void Game::ShowShortestPath()
{
    for (auto pair : shortest_path)
    {
        DrawCircle(pair.first * CELL_SIZE + CELL_SIZE / 2, pair.second * CELL_SIZE + CELL_SIZE / 2, 3, GOLD);
    }
}

void Game::Unload()
{
    food.unload(); // Unloads food texture when game closes
}
//the graphic function at the start of the game
void Game::StartGame(double interval)
{
    snake.Reset();
    food.position = food.GenerateRandomPos(snake.body);
    shortest_path.clear();
    score = 0;
    move_interval = interval;
    running = true;
    state = 1;
}