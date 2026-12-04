
#pragma once

#include "grid.hpp"
#include "grid_file.hpp"

class Simulation
{
public:
    Simulation(int width, int height, int cellSize);

    void Draw(sf::RenderTarget& target) const;

    void SetCellValue(int row, int column, int value);

    int CountLiveNeighbours(int row, int column) const;

    void Update();

    bool LoadFromFile(
        const GridFile& file,
        const std::string& filename
    );

    void Resize(int rows, int columns);

private:
    Grid grid;
    Grid tempGrid;
};
