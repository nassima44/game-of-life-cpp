
#pragma once

#include <vector>
#include <SFML/Graphics.hpp>
#include "cell.hpp"

class Grid
{
public:
    Grid(int width, int height, int cellSize);

    void SetValue(int row, int column, int value);
    int GetValue(int row, int column) const;

    int GetRows() const;
    int GetColumns() const;

    void FillRandom();

    void Draw(sf::RenderTarget& target) const;

    void Resize(int rows, int columns);

private:
    int rows;
    int columns;
    
    std::vector<std::vector<Cell>> cells;
};
