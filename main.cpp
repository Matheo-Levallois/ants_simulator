#include <SFML/Graphics.hpp>
#include "Cell.hpp"
#include "Field.hpp"

namespace {

sf::Color colorForCell(const Cell* cell) {
    char symbol = cell->getSymbol();
    switch (symbol) {
        case 'C':
            return sf::Color(190, 55, 55);
        case '#':
            return sf::Color(0, 0, 0);
        case 'F':
            return sf::Color(235, 190, 55);
        default:
            if (cell->isExplored()) {
                int pheromones = cell->getPheromones();

                if (pheromones < 200)
                    return sf::Color(207, 230, 204);
                else if (pheromones < 400)
                    return sf::Color(143, 224, 168);
                else if (pheromones < 600)
                    return sf::Color(80, 200, 120);
                else if (pheromones < 800)
                    return sf::Color(30, 127, 77);
                else
                    return sf::Color(11, 61, 46);
            }
            else {
                return sf::Color(65, 65, 65);
            }   
        }
    }
}

int main() {
    Field field = Field::createField(210, 201);
    sf::RenderWindow window(
        sf::VideoMode(804, 840),
        "Fourmis - rouge: colonie, gris: obstacle, jaune: nourriture"
    );
    window.setVerticalSyncEnabled(true);

    const float cellWidth = static_cast<float>(window.getSize().x) / field.getWidth();
    const float cellHeight = static_cast<float>(window.getSize().y) / field.getHeight();
    sf::RectangleShape cellShape;
    cellShape.setSize(sf::Vector2f(cellWidth - 1.0f, cellHeight - 1.0f));

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }

        window.clear(sf::Color(30, 30, 30));
        for (int y = 0; y < field.getHeight(); ++y) {
            for (int x = 0; x < field.getWidth(); ++x) {
                const Cell* cell = field.getCell(x, y);
                cellShape.setPosition(x * cellWidth, y * cellHeight);
                cellShape.setFillColor(colorForCell(cell));
                window.draw(cellShape);
            }
        }
        window.display();
    }

    return 0;
}
