#include <raylib.h>
#include <iostream>
#include "grid.hpp"

void Grid::Draw()
{
    for (int row = 0; row < rows; row++)
    {

        for (int column = 0; column < columns; column++)
        {
            Color color = cells[row][column] ? Color{0, 255, 0, 255} : Color{55, 55, 55, 255};
            DrawRectangle(column * cellSize, row * cellSize, cellSize - 1, cellSize - 1, color);
        }
    }
}

void Grid::SetValue(int row, int column, int value)
{

    if (IsWithinBounds(row, column))
    {
        cells[row][column] = value;
    }
}

int Grid::GetValue(int row, int column)
{
    if (!IsWithinBounds(row, column))
    {
        return 0;
    }
    return cells[row][column];
}

bool Grid::IsWithinBounds(int row, int column)
{
    if (row < 0 || row >= rows || column < 0 || column >= columns)
    {
        return false;
    }

    return true;
}

void Grid::FillRandom()
{

    for (int row = 0; row < rows; row++)
    {
        for (int column = 0; column < columns; column++)
        {
            int cellValue = GetRandomValue(0, 4);
            SetValue(row, column, cellValue == 1 ? 1 : 0);
        }
    }
}

void Grid::PrintGrid()
{

    for (int row = 0; row < rows; row++)
    {
        for (int column = 0; column < columns; column++)
        {
            std::cout << cells[row][column] << " ";
        }
        std::cout << "\n";
    }
    std::cout << "-----------" << std::endl;
}

void Grid::Clear()
{
    for (int row = 0; row < rows; row++)
    {
        for (int column = 0; column < columns; column++)
        {
            SetValue(row, column, 0);
        }
    }
}

void Grid::toggleCell(int row, int column)
{
    int newValue = GetValue(row, column) == 0 ? 1 : 0;
    SetValue(row, column, newValue);
}
