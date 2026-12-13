#pragma once

#include "grid.hpp"

class Simulation
{
    public:
        Simulation(int width, int height, int cellSize);
        void Draw();
        int CountLiveNeighbors(int row, int column);
        bool IsRunning();
        void Update();
        void Start();
        void Stop();
        void ClearGrid();
        void CreateRandomState();
        void ToggleCellAlive(int row, int column);
        void ToggleCellDead(int row, int column);

    private:
        Grid grid;
        Grid tempGrid;
        bool run;
};
