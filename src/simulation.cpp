#include <vector>
#include <utility>
#include "simulation.hpp"

Simulation::Simulation(int width, int height, int cellSize) :
    grid(width, height, cellSize),
    tempGrid(width, height, cellSize),
    run(false) {};

void Simulation::Draw()
{
    grid.Draw();
}

int Simulation::CountLiveNeighbors(int row, int column)
{
    int liveNeighbors = 0;
    std::vector<std::pair<int, int>> neighborOffsets =
    {
        { -1, 0 },   // above
        { 1, 0 },    // below
        { 0, -1 },   // left
        { 0, 1 },    // right
        { -1, -1 },  // above-left
        { -1, 1 },   // above-right
        { 1, -1 },   // below-left
        { 1, 1 }     // below-right
    };

    for (const auto& offset : neighborOffsets)
    {
        // Note: the grid wraps around
        int neighborRow = (row + offset.first + grid.GetRows()) % grid.GetRows();
        int neighborColumn = (column + offset.second + grid.GetColumns()) % grid.GetColumns();
        liveNeighbors += grid.GetValue(neighborRow, neighborColumn);
    }

    return liveNeighbors;
}

bool Simulation::IsRunning()
{
    return run;
}

void Simulation::Start()
{
    run = true;
}

void Simulation::Stop()
{
    run = false;
}

void Simulation::ClearGrid()
{
    if (!IsRunning())
    {
        grid.Clear();
    }
}

void Simulation::CreateRandomState()
{
    if (!IsRunning())
    {
        grid.FillRandom();
    }
}

void Simulation::ToggleCellAlive(int row, int column)
{
    if (!IsRunning())
    {
        grid.SetValue(row, column, 1);
    }
}

void Simulation::ToggleCellDead(int row, int column)
{
    if (!IsRunning())
    {
        grid.SetValue(row, column, 0);
    }
}

void Simulation::Update()
{
    if (IsRunning())
    {
        for (int row = 0; row < grid.GetRows(); row++)
        {
            for (int column = 0; column < grid.GetColumns(); column++)
            {
                int liveNeighbors = CountLiveNeighbors(row, column);
                int cellValue = grid.GetValue(row, column);

                if (cellValue == 1)
                {
                    if (liveNeighbors < 2 || liveNeighbors > 3)
                    {
                        tempGrid.SetValue(row, column, 0);
                    }
                    else
                    {
                        tempGrid.SetValue(row, column, 1);
                    }
                }

                if (cellValue == 0)
                {
                    if (liveNeighbors == 3)
                    {
                        tempGrid.SetValue(row, column, 1);
                    }
                    else
                    {
                        tempGrid.SetValue(row, column, 0);
                    }
                }
            }
        }

        grid = tempGrid;
    }
}
