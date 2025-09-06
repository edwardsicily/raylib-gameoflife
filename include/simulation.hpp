#pragma once
#include "grid.hpp"

class Simulation
{
private:
    Grid grid;
    Grid tempGrid;
    bool isRunning;

public:
    Simulation(int width, int height, int cellSize)
        : grid(width, height, cellSize),
          tempGrid(width, height, cellSize),
          isRunning(false) {};
    void Draw();
    void SetCellValue(int row, int column, int value);
    int CountLiveNeighbors(int row, int column);
    void Update();
    bool GetRunningStatus()
    {
        return isRunning;
    }
    void StartSimulation()
    {
        isRunning = true;
    };
    void StopSimulation()
    {
        isRunning = false;
    };
    void ToggleSimulationRunningState()
    {
        isRunning ? StopSimulation() : StartSimulation();
    }
    void ClearGrid();
    void CreateRandomState();
    void toggleCell(int row, int column);
};
