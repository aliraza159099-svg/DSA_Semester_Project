#ifndef H_GRIDGRAPH
#define H_GRIDGRAPH
#include "globals.h"
#include <vector>
#include "snake.h"

class GridGraph
{
public:
    GridGraph();

    std::vector<std::pair<int, int>> BFS(Snake &snake, std::pair<int, int> food_position);

private:
    std::vector<std::pair<int, int>> Graph[CELL_COUNT][CELL_COUNT];
};

#endif