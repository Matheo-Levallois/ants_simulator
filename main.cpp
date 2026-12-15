#include <SFML/Graphics.hpp>

#include "include/Action/ScoutMove.hpp"
#include "include/Ants/Scout.hpp"
#include "include/Ants/queen.hpp"
#include "include/Cell.hpp"
#include "include/Food.hpp"
#include "include/Field.hpp"

#include <memory>
#include <utility>

namespace {

sf::Color colorForCell(const Cell* cell) {
    if (const auto* food = dynamic_cast<const Food*>(cell); food && food->isDepleted()) {
        return sf::Color::White;
    }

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
    int countHours = 0;
    Field field = Field::createField(210, 201);
    sf::RenderWindow window(
        sf::VideoMode(804, 840),
        "Fourmis - scout bleu, colonie rouge, obstacle gris, nourriture jaune"
    );
    auto scout = std::make_unique<Scout>();
    scout->setCurrentCell(field.getColony());
    scout->setAction(std::make_shared<ScoutMove>());
    field.getColony()->addAnt(std::move(scout));

    auto queen = std::make_unique<Queen>();
    queen->setCurrentCell(field.getColony());
    
    queen->createAnt(queen->getCurrentCell());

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

        field.expandColonyIfNeeded();

        
        //scout->executeAction(field);

        countHours++;
        if (countHours == 24) {
            field.updatePheromones();
            Colony* colony = field.getColony();
            if (Cell* spawnCell = field.getAvailableColonyCell()) {
                colony->addAnt(queen->createAnt(spawnCell));
            }
            countHours = 0;

        }
        
        for (auto& ant : field.getColony()->getAnts()) {
            ant->executeAction(field);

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

        for (auto& ant : field.getColony()->getAnts()) {

            const Cell* antCell = ant->getCurrentCell();
            if (antCell) {
                cellShape.setPosition(antCell->getX() * cellWidth, antCell->getY() * cellHeight);
                cellShape.setFillColor(sf::Color(60, 170, 255));
                window.draw(cellShape);
            }


        }

        

        window.display();
    }

    return 0;
}
