
#include <SFML/Graphics.hpp>

#include <iostream>
#include <optional>

#include "simulation.hpp"
#include "text_grid_file.hpp"

int main()
{
    const int width = 750;
    const int height = 750;
    const int cellSize = 5;

    Simulation simulation(width, height, cellSize);

    TextGridFile file;

    if (!simulation.LoadFromFile(file, "patterns/test.txt"))
    {
        std::cerr << "Impossible de charger le fichier" << std::endl;
        return 1;
    }

    sf::RenderWindow window(
        sf::VideoMode({750, 750}),
        "Jeu de la vie"
    );

    window.setFramerateLimit(12);

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        simulation.Update();

        window.clear(sf::Color::White);
        simulation.Draw(window);
        window.display();
    }

    return 0;
}
