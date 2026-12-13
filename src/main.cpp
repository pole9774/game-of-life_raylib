#include <raylib.h>
#include "simulation.hpp"
#include "config.h"

double lastUpdateTime = 0;

bool UpdateTriggered(double interval)
{
    double currentTime = GetTime();

    if (currentTime - lastUpdateTime >= interval)
    {
        lastUpdateTime = currentTime;
        return true;
    }

    return false;
}

int main() 
{
    int simFps = 12;

    InitWindow(Config::windowWidth, Config::windowHeight + 36, "Game of Life");
    SetTargetFPS(Config::fps);

    Simulation simulation(Config::windowWidth, Config::windowHeight, Config::cellSize);

    while (WindowShouldClose() == false)
    {
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            Vector2 mousePosition = GetMousePosition();
            int row = mousePosition.y / Config::cellSize;
            int column = mousePosition.x / Config::cellSize;
            simulation.ToggleCellAlive(row, column);
        }
        else if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT))
        {
            Vector2 mousePosition = GetMousePosition();
            int row = mousePosition.y / Config::cellSize;
            int column = mousePosition.x / Config::cellSize;
            simulation.ToggleCellDead(row, column);
        }
        else if (IsKeyPressed(KEY_ENTER))
        {
            simulation.Start();
            lastUpdateTime = GetTime();
            SetWindowTitle("Game of Life is running...");
        }
        else if (IsKeyPressed(KEY_SPACE))
        {
            simulation.Stop();
            SetWindowTitle("Game of Life has stopped.");
        }
        else if (IsKeyPressed(KEY_UP))
        {
            if (simFps < 59)
            {
                simFps += 2;
            }
            
        }
        else if (IsKeyPressed(KEY_DOWN))
        {
            if (simFps > 3)
            {
                simFps -= 2;
            }
        }
        else if (IsKeyPressed(KEY_R))
        {
            simulation.CreateRandomState();
        }
        else if (IsKeyPressed(KEY_C))
        {
            simulation.ClearGrid();
        }

        if (UpdateTriggered(1.0 / simFps))
        {
            simulation.Update();
        }

        BeginDrawing();
        ClearBackground(Config::grey);

        simulation.Draw();

        const char* infoText = TextFormat("%d gens/s   |   start simulation: ENTER   pause: SPACE   up fps: UP   lower fps: DOWN   fill random: R   clear: C   toggle cell: MOUSE L/R", simFps);
        DrawText(infoText, 15, Config::windowHeight + 10, 18, WHITE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
