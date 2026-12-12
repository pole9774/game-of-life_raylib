#pragma once

#include "grid.hpp"

class Simulation
{
    public:
        Simulation(int width, int height, int cellSize);
        void Draw();
        void SetCellValue(int row, int column, int value);
        int CountLiveNeighbors(int row, int column);
        bool IsRunning();
        void Update();
        void Start();
        void Stop();
        void ClearGrid();
        void CreateRandomState();
        void ToggleCell(int row, int column);

    private:
        Grid grid;
        Grid tempGrid;
        bool run;
};
