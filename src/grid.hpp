#pragma once

#include <vector>

class Grid
{
    public:
        Grid(int width, int height, int cellSize);
        void Draw();
        void SetValue(int row, int column, int value);
        int GetValue(int row, int column);
        int GetRows();
        int GetColumns();
        void FillRandom();
        void Clear();
        void ToggleCell(int row, int column);
    
    private:
        int rows;
        int columns;
        int cellSize;
        std::vector<std::vector<int>> cells;

        bool IsWithinBounds(int row, int column);
};
