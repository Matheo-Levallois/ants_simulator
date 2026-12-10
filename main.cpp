#include <SFML/Graphics.hpp>

#include "include/Action/ScoutMove.hpp"
#include "include/Ants/Scout.hpp"
#include "include/Ants/queen.hpp"
#include "include/Cell.hpp"
#include "include/Field.hpp"

#include <memory>
#include <utility>
#include <iostream>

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
    int countHours = 0;
    Field field = Field::createField(210, 201);
    const int mapWidth = 804;
    const int panelWidth = 300;
    const int mapHeight = 840;

    sf::RenderWindow window(sf::VideoMode(mapWidth + panelWidth, mapHeight),"Fourmiliere");

    auto scout = std::make_unique<Scout>();
    scout->setCurrentCell(field.getColony());
    scout->setAction(std::make_shared<ScoutMove>());
    field.getColony()->addAnt(std::move(scout));

    auto queen = std::make_unique<Queen>();
    queen->setCurrentCell(field.getColony());
    
    queen->createAnt();

    window.setVerticalSyncEnabled(true);

    const float cellWidth = static_cast<float>(mapWidth) / field.getWidth();
    const float cellHeight = static_cast<float>(mapHeight) / field.getHeight();
    sf::RectangleShape cellShape;
    cellShape.setSize(sf::Vector2f(cellWidth - 1.0f, cellHeight - 1.0f));


    sf::Font font;

    if (!font.loadFromFile("assets/arial.ttf")) {
        std::cerr << "Erreur : impossible de charger la police !" << std::endl;
        return -1;
    }

    sf::Text infoText;
    infoText.setFont(font);
    infoText.setCharacterSize(24);
    infoText.setFillColor(sf::Color::White);
    infoText.setPosition(mapWidth + 20, 30);

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }

        
        //scout->executeAction(field);

        countHours++;
        if (countHours == 24) {
            field.updatePheromones();
            field.getColony()->addAnt(std::move(queen->createAnt()));
            field.getColony()->addAnt(std::move(queen->createAnt()));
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

        // Fond du panneau
        sf::RectangleShape panel(sf::Vector2f(panelWidth, mapHeight));
        panel.setPosition(mapWidth, 0);
        panel.setFillColor(sf::Color(45, 45, 45));
        window.draw(panel);

        // Informations
        std::string info =
            "SIMULATION\n"
            "--------------------\n\n"
            "Heures : " + std::to_string(countHours) + "\n\n"
            "Fourmis : " +
            std::to_string(field.getColony()->getAnts().size()) + "\n\n";

        infoText.setString(info);
        window.draw(infoText);

        

        window.display();
    }

    return 0;
}
