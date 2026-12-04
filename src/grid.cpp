
#include "grid.hpp"
#include <random>

Grid::Grid(int width, int height, int cellSize)
    : rows(height / cellSize),
      columns(width / cellSize),
      cells(rows, std::vector<Cell>(columns))
{}

void Grid::SetValue(int row, int column, int value)
{
    if (row >= 0 && row < rows &&
        column >= 0 && column < columns)
    {
        cells[row][column].SetAlive(value == 1);
    }
}

int Grid::GetValue(int row, int column) const
{
    if (row >= 0 && row < rows &&
        column >= 0 && column < columns)
    {
        return cells[row][column].IsAlive() ? 1 : 0;
    }

    return 0;
}

int Grid::GetRows() const
{
    return rows;
}

int Grid::GetColumns() const
{
    return columns;
}

void Grid::FillRandom()
{
    static std::mt19937 generator(std::random_device{}());
    std::uniform_int_distribution<int> distribution(0, 4);

    for (int row = 0; row < rows; row++)
    {
        for (int column = 0; column < columns; column++)
        {
            cells[row][column].SetAlive(
                distribution(generator) == 4
            );
        }
    }
}


void Grid::Draw(sf::RenderTarget& target) const
{
    // Dimensions de la zone de dessin
    sf::Vector2u windowSize = target.getSize();

    // Taille dynamique des cellules
    float cellWidth =
        static_cast<float>(windowSize.x) / columns;

    float cellHeight =
        static_cast<float>(windowSize.y) / rows;

    sf::RectangleShape rectangle;

    rectangle.setSize(sf::Vector2f(
        cellWidth - 1.f,
        cellHeight - 1.f
    ));

    for (int row = 0; row < rows; row++)
    {
        for (int column = 0; column < columns; column++)
        {
            if (cells[row][column].IsAlive())
            {
                rectangle.setFillColor(sf::Color::Black);
            }
            else
            {
                rectangle.setFillColor(sf::Color(200, 200, 200));
            }

            rectangle.setPosition(sf::Vector2f(
                column * cellWidth,
                row * cellHeight
            ));

            target.draw(rectangle);
        }
    }
}


void Grid::Resize(int newRows, int newColumns)
{
    if (newRows <= 0 || newColumns <= 0)
        return;

    rows = newRows;
    columns = newColumns;

    cells = std::vector<std::vector<Cell>>(
        rows,
        std::vector<Cell>(columns)
    );
}