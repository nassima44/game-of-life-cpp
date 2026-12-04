#include "graphic_mode.hpp"

#include <algorithm>
#include <optional>
#include <string>

GraphicMode::GraphicMode(int delay)
    : delayMs(delay)
{
}

void GraphicMode::Run(Simulation& simulation)
{
    const Grid& grid = simulation.GetGrid();

    // taille d'une case en pixels, pour que la fenêtre fasse au plus 750 pixels de côté
    int cellSize = 750 / std::max(grid.GetRows(), grid.GetColumns());
    if (cellSize < 2)
        cellSize = 2;

    unsigned int width = grid.GetColumns() * cellSize;
    unsigned int height = grid.GetRows() * cellSize;

    sf::RenderWindow window(sf::VideoMode({width, height}), "Jeu de la vie");
    window.setFramerateLimit(60); // la boucle tourne au plus 60 fois par seconde

    sf::Clock clock;     // chronomètre : temps écoulé depuis la dernière itération
    bool stable = false; // passe à true quand la grille n'évolue plus

    // boucle principale : elle tourne tant que la fenêtre est ouverte
    while (window.isOpen())
    {
        // 1. ce que l'utilisateur a fait (fermer la fenêtre, appuyer sur une touche)
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
            else if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                // flèche Haut : délai divisé par 2, donc plus rapide
                if (key->code == sf::Keyboard::Key::Up && delayMs > 10)
                    delayMs = delayMs / 2;

                // flèche Bas : délai multiplié par 2, donc plus lent
                if (key->code == sf::Keyboard::Key::Down && delayMs < 2000)
                    delayMs = delayMs * 2;
            }
        }

        // 2. une nouvelle itération, seulement quand le délai est écoulé.
        // La boucle tourne en continu pour réagir tout de suite au clavier,
        // mais on ne calcule pas une itération à chaque tour : c'est le chronomètre
        // qui permet de contrôler la vitesse.
        if (!stable && clock.getElapsedTime().asMilliseconds() >= delayMs)
        {
            // Update() renvoie false si rien n'a changé : la grille est alors stable
            stable = !simulation.Update();
            clock.restart();
        }

        // 3. le titre de la fenêtre et le dessin
        std::string title = "Jeu de la vie - iteration " + std::to_string(simulation.GetIteration())
                            + " - " + std::to_string(delayMs) + " ms (fleches Haut/Bas)";
        if (stable)
            title += " - STABLE";
        window.setTitle(title);

        window.clear(sf::Color::White);
        Draw(window, simulation.GetGrid());
        window.display();
    }
}

void GraphicMode::Draw(sf::RenderTarget& target, const Grid& grid) const
{
    // Dimensions de la zone de dessin
    sf::Vector2u windowSize = target.getSize();

    // Taille dynamique des cellules
    float cellWidth = static_cast<float>(windowSize.x) / grid.GetColumns();
    float cellHeight = static_cast<float>(windowSize.y) / grid.GetRows();

    // un seul rectangle, qu'on déplace pour chaque cellule.
    // Il fait 1 pixel de moins que la case pour laisser apparaître le quadrillage.
    sf::RectangleShape rectangle;
    rectangle.setSize(sf::Vector2f(cellWidth - 1.f, cellHeight - 1.f));

    for (int row = 0; row < grid.GetRows(); row++)
    {
        for (int column = 0; column < grid.GetColumns(); column++)
        {
            // noir pour une cellule vivante, gris clair pour une cellule morte
            if (grid.GetValue(row, column) == 1)
            {
                rectangle.setFillColor(sf::Color::Black);
            }
            else
            {
                rectangle.setFillColor(sf::Color(200, 200, 200));
            }

            // la colonne donne la position horizontale (x), la ligne la verticale (y)
            rectangle.setPosition(sf::Vector2f(column * cellWidth, row * cellHeight));
            target.draw(rectangle);
        }
    }
}
