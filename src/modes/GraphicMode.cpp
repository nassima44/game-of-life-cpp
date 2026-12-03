#include "modes/GraphicMode.hpp"

#include <algorithm>
#include <optional>
#include <stdexcept>
#include <string>

namespace
{
const sf::Time MIN_DELAY = sf::milliseconds(10);
const sf::Time MAX_DELAY = sf::milliseconds(2000);
const int MAX_WINDOW_SIZE = 800; // en pixels
}

GraphicMode::GraphicMode(int delayMs)
    : delay(sf::milliseconds(delayMs)),
      paused(false),
      cellSize(10)
{
    if (delayMs <= 0)
    {
        throw std::invalid_argument("le délai doit être strictement positif");
    }
}

void GraphicMode::run(Game& game)
{
    cellSize = computeCellSize(game.getGrid());
    unsigned int width = static_cast<unsigned int>(game.getGrid().getCols() * cellSize);
    unsigned int height = static_cast<unsigned int>(game.getGrid().getRows() * cellSize);

    sf::RenderWindow window(sf::VideoMode({width, height}), "Jeu de la vie");
    window.setFramerateLimit(60);

    sf::Clock clock; // mesure le temps écoulé depuis la dernière itération
    bool stable = false;

    while (window.isOpen())
    {
        handleEvents(window);

        // On ne calcule une nouvelle itération que si le délai est écoulé.
        if (!paused && !stable && clock.getElapsedTime() >= delay)
        {
            stable = !game.step(); // step() renvoie false quand la grille n'a pas changé
            clock.restart();
        }

        updateTitle(window, game, stable);
        draw(window, game.getGrid());
    }
}

void GraphicMode::handleEvents(sf::RenderWindow& window)
{
    while (const std::optional event = window.pollEvent())
    {
        if (event->is<sf::Event::Closed>())
        {
            window.close();
        }
        else if (const auto* key = event->getIf<sf::Event::KeyPressed>())
        {
            switch (key->code)
            {
            case sf::Keyboard::Key::Escape:
                window.close();
                break;
            case sf::Keyboard::Key::Up: // plus rapide : on divise le délai par 2
                delay = std::max(delay / 2.f, MIN_DELAY);
                break;
            case sf::Keyboard::Key::Down: // plus lent : on multiplie le délai par 2
                delay = std::min(delay * 2.f, MAX_DELAY);
                break;
            case sf::Keyboard::Key::Space:
                paused = !paused;
                break;
            default:
                break;
            }
        }
    }
}

void GraphicMode::draw(sf::RenderWindow& window, const Grid& grid) const
{
    window.clear(sf::Color(30, 30, 30));

    // Un seul rectangle, déplacé pour chaque cellule vivante (comme dans le squelette fourni).
    // Il fait 1 pixel de moins que la cellule pour laisser apparaître le quadrillage.
    float side = static_cast<float>(cellSize - 1);
    sf::RectangleShape shape({side, side});
    shape.setFillColor(sf::Color(240, 240, 240));

    for (int row = 0; row < grid.getRows(); ++row)
    {
        for (int col = 0; col < grid.getCols(); ++col)
        {
            if (grid.cellAt(row, col).isAlive())
            {
                shape.setPosition({static_cast<float>(col * cellSize), static_cast<float>(row * cellSize)});
                window.draw(shape);
            }
        }
    }
    window.display();
}

void GraphicMode::updateTitle(sf::RenderWindow& window, const Game& game, bool stable)
{
    std::string newTitle = "Jeu de la vie - iteration " + std::to_string(game.getIteration())
                           + " - delai " + std::to_string(delay.asMilliseconds()) + " ms";
    if (stable)
    {
        newTitle += " - STABLE";
    }
    else if (paused)
    {
        newTitle += " - PAUSE";
    }
    newTitle += "  [Haut/Bas : vitesse, Espace : pause]";

    if (newTitle != title) // on ne change le titre que s'il a changé
    {
        title = newTitle;
        window.setTitle(title);
    }
}

int GraphicMode::computeCellSize(const Grid& grid)
{
    // On choisit une taille de cellule pour que la fenêtre fasse au plus ~800 pixels.
    int largest = std::max(grid.getRows(), grid.getCols());
    return std::clamp(MAX_WINDOW_SIZE / largest, 2, 40);
}
