
#include "simulation.hpp"
#include <vector>
#include <utility>

Simulation::Simulation(int width, int height, int cellSize)
    : grid(width, height, cellSize),
      tempGrid(width, height, cellSize)
{
    grid.FillRandom();
}

void Simulation::Draw(sf::RenderTarget& target) const
{
    grid.Draw(target);
}

void Simulation::SetCellValue(
    int row,
    int column,
    int value
)
{
    grid.SetValue(row, column, value);
}

bool Simulation::LoadFromFile(
    const GridFile& file,
    const std::string& filename
)
{
    if (!file.Load(filename, grid))
        return false;

    tempGrid.Resize(grid.GetRows(), grid.GetColumns());

    return true;
}

int Simulation::CountLiveNeighbours(
    int row,
    int column
) const
{
    int count = 0;

    std::vector<std::pair<int, int>> offsets =
    {
        {-1, 0}, {1, 0},
        {0, -1}, {0, 1},
        {-1, -1}, {-1, 1},
        {1, -1}, {1, 1}
    };

    for (const auto& offset : offsets)
    {
        int neighbourRow =
            (row + offset.first + grid.GetRows())
            % grid.GetRows();

        int neighbourColumn =
            (column + offset.second + grid.GetColumns())
            % grid.GetColumns();

        count += grid.GetValue(
            neighbourRow,
            neighbourColumn
        );
    }

    return count;
}

void Simulation::Update()
{
    for (int row = 0; row < grid.GetRows(); row++)
    {
        for (int column = 0; column < grid.GetColumns(); column++)
        {
            int neighbours = CountLiveNeighbours(row, column);
            int alive = grid.GetValue(row, column);

            if (alive == 1)
            {
                tempGrid.SetValue(
                    row, column,
                    (neighbours < 2 || neighbours > 3) ? 0 : 1
                );
            }
            else
            {
                tempGrid.SetValue(
                    row, column,
                    neighbours == 3 ? 1 : 0
                );
            }
        }
    }

    grid = tempGrid;
}

void Simulation::Resize(int rows, int columns)
{
    grid.Resize(rows, columns);
    tempGrid.Resize(rows, columns);
}