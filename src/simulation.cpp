#include <vector>
#include <utility>
#include <iostream>
#include "simulation.hpp"

void Simulation::Draw()
{
    grid.Draw();
}

void Simulation::SetCellValue(int row, int column, int value)
{
    grid.SetValue(row, column, value);
}

int Simulation::CountLiveNeighbors(int row, int column)
{
    int liveNeightBors = 0;
    std::vector<std::pair<int, int>> neighborOffset{
        {-1, 0},   // above
        {-1, 1},   // top right
        {0, 1},    // rigth
        {1, 1},    // bottom right
        {1, 0},    // below
        {1, -1},   // bottom left
        {0, -1},   // left
        {-1, -1}}; // top left

    for (const auto &offset : neighborOffset)
    {
        int neighborRow = (row + offset.first + grid.GetRows()) % grid.GetRows();
        int neighborColumn = (column + offset.second + grid.GetColumns()) % grid.GetColumns();

        // std::cout << neighborRow << std::endl;
        liveNeightBors += grid.GetValue(neighborRow, neighborColumn);
    }

    return liveNeightBors;
}

void Simulation::Update()
{
    if (!isRunning)
    {
        return;
    }
    // std::cout << "Updated grid" << std::endl;

    for (int row = 0; row < grid.GetRows(); row++)
    {
        for (int column = 0; column < grid.GetColumns(); column++)
        {
            int liveNeighbors = CountLiveNeighbors(row, column);
            int cellValue = grid.GetValue(row, column);

            if (cellValue == 1)
            {
                if (liveNeighbors > 3 || liveNeighbors < 2)
                {
                    // cell dies

                    tempGrid.SetValue(row, column, 0);
                }
                else
                {
                    // cell survives
                    tempGrid.SetValue(row, column, 1);
                }
            }
            else
            {
                if (liveNeighbors == 3)
                {
                    // back to life
                    tempGrid.SetValue(row, column, 1);
                }
                else
                {

                    // stll dead :(
                    tempGrid.SetValue(row, column, 0);
                }
            }
        }
    }

    // std::cout << "Updated grid" << std::endl;

    // tempGrid.PrintGrid();

    grid = tempGrid;
}

void Simulation::ClearGrid()
{
    if (!GetRunningStatus())
    {
        grid.Clear();
    }
}

void Simulation::CreateRandomState()
{
    if (!GetRunningStatus())
    {
        grid.FillRandom();
    }
}

void Simulation::toggleCell(int row, int column)
{
    if (!GetRunningStatus())
    {
        grid.toggleCell(row, column);
    }
}
