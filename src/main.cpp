#include <raylib.h>
#include "simulation.hpp"
#include "config.h"

int main() 
{
    int FPS = 12;

    InitWindow(Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT + 36, "Game of Life");
    SetTargetFPS(FPS);

    Simulation simulation(Config::WINDOW_WIDTH, Config::WINDOW_HEIGHT, Config::CELL_SIZE);

    while (WindowShouldClose() == false)
    {
        if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
        {
            Vector2 mousePosition = GetMousePosition();
            int row = mousePosition.y / Config::CELL_SIZE;
            int column = mousePosition.x / Config::CELL_SIZE;
            simulation.ToggleCell(row, column);
        }
        else if (IsKeyPressed(KEY_ENTER))
        {
            simulation.Start();
            SetWindowTitle("Game of Life is running...");
        }
        else if (IsKeyPressed(KEY_SPACE))
        {
            simulation.Stop();
            SetWindowTitle("Game of Life has stopped.");
        }
        else if (IsKeyPressed(KEY_UP))
        {
            if (FPS < 59)
            {
                FPS += 2;
                SetTargetFPS(FPS);
            }
            
        }
        else if (IsKeyPressed(KEY_DOWN))
        {
            if (FPS > 5)
            {
                FPS -= 2;
                SetTargetFPS(FPS);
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

        simulation.Update();

        BeginDrawing();
        ClearBackground(Config::GREY);

        simulation.Draw();

        const char* infoText = TextFormat("FPS: %d  |  start simulation: ENTER   pause: SPACE   up fps: UP   lower fps: DOWN   fill random: R   clear: C   toggle cell = MOUSE LEFT", FPS);
        DrawText(infoText, 15, Config::WINDOW_HEIGHT + 10, 18, WHITE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
