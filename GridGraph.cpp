#include "GridGraph.h"
#include <queue>
#include <algorithm>
#include <snake.h>

GridGraph::GridGraph()
{
    // Adding to each vertex of the graph its surronding vertices

    for (int i = 0; i < CELL_COUNT; i++)
    {
        for (int j = 0; j < CELL_COUNT; j++)
        {

            if (i - 1 >= 0)
                this->Graph[i][j].push_back({i - 1, j});
            // Right
            if (i + 1 < CELL_COUNT)
                this->Graph[i][j].push_back({i + 1, j});

            // UP
            if (j - 1 >= 0)
                this->Graph[i][j].push_back({i, j - 1});

            // Down
            if (j + 1 < CELL_COUNT)
                this->Graph[i][j].push_back({i, j + 1});
        }
    }
}
std::vector<std::pair<int, int>> GridGraph::BFS(Snake &snake, std::pair<int, int> food_position)
{
    bool visited[CELL_COUNT][CELL_COUNT] = {false};
    // Initializing all the predecessor to -1
    std::vector<std::vector<std::pair<int, int>>> predecessor(CELL_COUNT, std::vector(CELL_COUNT, std::pair<int, int>({-1, -1})));

    std::queue<std::pair<int, int>> q;

    // Pushing the intial starting position from the snake

    q.push({snake.body.getFront().x, snake.body.getFront().y});
    for (int i = 0; i < snake.body.counter; i++)
    {
        visited[(int)snake.body[i].x][(int)snake.body[i].y] = true;
    }
    while (!q.empty())
    {
        std::pair<int, int> current_position = q.front();
        q.pop();
        // new postion is the food position then stop;
        if (current_position.first == food_position.first && current_position.second == food_position.second)
        {
            break;
        }

        // Go Through the grid vector and push to queue;
        for (size_t i = 0; i < this->Graph[current_position.first][current_position.second].size(); i++)
        {
            std::pair<int, int> new_position = this->Graph[current_position.first][current_position.second][i];
            if (!visited[new_position.first][new_position.second])
            {

                // new position previous is the current position
                predecessor[new_position.first][new_position.second] = current_position;
                visited[new_position.first][new_position.second] = true;
                q.push(new_position);
            }
        }
    }
    std::vector<std::pair<int, int>> vector_to_return;
    if (visited[food_position.first][food_position.second])
    {
        std::pair<int, int> current = food_position;
        while (current.first != -1 && current.second != -1)
        {

            vector_to_return.push_back(current);

            current = predecessor[current.first][current.second];
        }
    }
    std::reverse(vector_to_return.begin(), vector_to_return.end());
    return vector_to_return;
}
