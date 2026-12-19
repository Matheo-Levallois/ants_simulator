#include <SFML/Graphics.hpp>

#include "include/Action/ScoutMove.hpp"
#include "include/Ants/Scout.hpp"
#include "include/Ants/Soldier.hpp"
#include "include/Ants/Slaver.hpp"
#include "include/Ants/Worker.hpp"
#include "include/Ants/queen.hpp"
#include "include/Cell.hpp"
#include "include/Food.hpp"
#include "include/Field.hpp"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <memory>
#include <sstream>
#include <string>
#include <unordered_set>
#include <utility>
#include <vector>

namespace {

constexpr int mapWidth = 804;
constexpr int mapHeight = 840;
constexpr int panelWidth = 300;
constexpr int hoursPerDay = 24;
constexpr int daysPerYear = 365;
constexpr int hoursPerYear = hoursPerDay * daysPerYear;
constexpr int antLifespanHours = 2 * hoursPerYear;
constexpr int queenLifespanHours = 10 * hoursPerYear;

sf::Color colorForCell(const Cell* cell) {
    if (const auto* food = dynamic_cast<const Food*>(cell); food && food->isDepleted()) {
        return sf::Color::White;
    }

    char symbol = cell->getSymbol();
    switch (symbol) {
        case 'C':
            return sf::Color(190, 55, 55);
        case '#':
            return sf::Color::Black;
        case 'F':
            return sf::Color(235, 190, 55);
        default:
            if (!cell->isExplored()) {
                return sf::Color(65, 65, 65);
            }

            const int pheromones = cell->getPheromones();
            if (pheromones < 200) {
                return sf::Color(207, 230, 204);
            }
            if (pheromones < 400) {
                return sf::Color(143, 224, 168);
            }
            if (pheromones < 600) {
                return sf::Color(80, 200, 120);
            }
            if (pheromones < 800) {
                return sf::Color(30, 127, 77);
            }
            return sf::Color(11, 61, 46);
    }
}

sf::Color colorForAnt(const ant::Ant& ant) {
    if (dynamic_cast<const Scout*>(&ant)) {
        return sf::Color(60, 170, 255);
    }
    if (dynamic_cast<const Worker*>(&ant)) {
        return sf::Color(80, 200, 120);
    }
    if (dynamic_cast<const Soldier*>(&ant)) {
        return sf::Color(220, 70, 70);
    }
    if (dynamic_cast<const Slaver*>(&ant)) {
        return sf::Color(180, 80, 220);
    }
    if (dynamic_cast<const Queen*>(&ant)) {
        return sf::Color(255, 215, 0);
    }
    return sf::Color(180, 180, 180);
}

void processEvents(sf::RenderWindow& window, int& simulationStepsPerFrame) {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Num1) {
                simulationStepsPerFrame = 1;
            } else if (event.key.code == sf::Keyboard::Num2) {
                simulationStepsPerFrame = 2;
            } else if (event.key.code == sf::Keyboard::Num3) {
                simulationStepsPerFrame = 5;
            } else if (event.key.code == sf::Keyboard::Num4) {
                simulationStepsPerFrame = 10;
            } else if (event.key.code == sf::Keyboard::Num5) {
                simulationStepsPerFrame = 25;
            } else if (event.key.code == sf::Keyboard::Num6) {
                simulationStepsPerFrame = 50;
            } else if (event.key.code == sf::Keyboard::Num7) {
                simulationStepsPerFrame = 100;
            } else if (event.key.code == sf::Keyboard::Num8) {
                simulationStepsPerFrame = 250;
            } else if (event.key.code == sf::Keyboard::Num9) {
                simulationStepsPerFrame = 500;
            }
        }
    }
}

sf::VertexArray createFieldVertices(
    const Field& field,
    float cellWidth,
    float cellHeight
) {
    sf::VertexArray vertices(sf::Quads, field.getWidth() * field.getHeight() * 4);
    for (int y = 0; y < field.getHeight(); ++y) {
        for (int x = 0; x < field.getWidth(); ++x) {
            const Cell* cell = field.getCell(x, y);
            const std::size_t base = static_cast<std::size_t>(y * field.getWidth() + x) * 4;
            const float left = x * cellWidth;
            const float top = y * cellHeight;
            const float right = left + cellWidth - 1.0f;
            const float bottom = top + cellHeight - 1.0f;
            vertices[base + 0].position = sf::Vector2f(left, top);
            vertices[base + 1].position = sf::Vector2f(right, top);
            vertices[base + 2].position = sf::Vector2f(right, bottom);
            vertices[base + 3].position = sf::Vector2f(left, bottom);
            const sf::Color color = colorForCell(cell);
            for (std::size_t corner = 0; corner < 4; ++corner) {
                vertices[base + corner].color = color;
            }
        }
    }
    return vertices;
}

void drawField(sf::RenderWindow& window, const Field& field, sf::VertexArray& vertices) {
    for (int y = 0; y < field.getHeight(); ++y) {
        for (int x = 0; x < field.getWidth(); ++x) {
            const std::size_t base = static_cast<std::size_t>(y * field.getWidth() + x) * 4;
            const sf::Color color = colorForCell(field.getCell(x, y));
            for (std::size_t corner = 0; corner < 4; ++corner) {
                vertices[base + corner].color = color;
            }
        }
    }
    window.draw(vertices);
}

void drawAnts(
    sf::RenderWindow& window,
    Colony& colony,
    sf::RectangleShape& cellShape,
    float cellWidth,
    float cellHeight,
    Queen* queen
) {
    for (const auto& ant : colony.getAnts()) {
        const Cell* antCell = ant->getCurrentCell();
        if (antCell) {
            cellShape.setPosition(antCell->getX() * cellWidth, antCell->getY() * cellHeight);
            cellShape.setFillColor(colorForAnt(*ant));
            window.draw(cellShape);
        }
    }

    if (queen && queen->getCurrentCell()) {
        const Cell* queenCell = queen->getCurrentCell();
        cellShape.setPosition(queenCell->getX() * cellWidth, queenCell->getY() * cellHeight);
        cellShape.setFillColor(colorForAnt(*queen));
        window.draw(cellShape);
    }
}

void drawAntLegend(sf::RenderWindow& window, const sf::Font& font) {
    sf::Text title("LEGENDE - FOURMIS", font, 18);
    title.setFillColor(sf::Color::White);
    title.setPosition(mapWidth + 20, 565);
    window.draw(title);

    const std::vector<std::pair<std::string, sf::Color>> entries = {
        {"Reine", sf::Color(255, 215, 0)},
        {"Ouvriere", sf::Color(80, 200, 120)},
        {"Eclaireuse", sf::Color(60, 170, 255)},
        {"Soldat", sf::Color(220, 70, 70)},
        {"Esclavagiste", sf::Color(180, 80, 220)}
    };

    sf::RectangleShape swatch(sf::Vector2f(14, 14));
    sf::Text label("", font, 16);
    label.setFillColor(sf::Color::White);
    for (std::size_t index = 0; index < entries.size(); ++index) {
        const float y = 600.0f + static_cast<float>(index) * 30.0f;
        swatch.setPosition(mapWidth + 22, y + 3);
        swatch.setFillColor(entries[index].second);
        window.draw(swatch);
        label.setString(entries[index].first);
        label.setPosition(mapWidth + 45, y);
        window.draw(label);
    }
}

void drawPanel(
    sf::RenderWindow& window,
    sf::Text& infoText,
    Colony& colony,
    int totalHours,
    double foodFound,
    bool queenAlive,
    int simulationStepsPerFrame
) {
    sf::RectangleShape panel(sf::Vector2f(panelWidth, mapHeight));
    panel.setPosition(mapWidth, 0);
    panel.setFillColor(sf::Color(45, 45, 45));
    window.draw(panel);

    const int year = totalHours / hoursPerYear;
    const int hourOfDay = totalHours % hoursPerDay;
    std::ostringstream colonyFood;
    colonyFood << std::fixed << std::setprecision(3) << colony.getFoodUnits();
    const std::string info =
        "SIMULATION\n"
        "--------------------\n\n"
        "Annees ecoulees : " + std::to_string(year) + "\n\n"
        "Heure du jour : " + std::to_string(hourOfDay) + " / 24\n\n"
        "Fourmis : " + std::to_string(colony.getAnts().size() + (queenAlive ? 1 : 0)) + "\n\n"
        "Vitesse : " + std::to_string(simulationStepsPerFrame) + " h/image\n\n"
        "Stock colonie : " + colonyFood.str() + " unites\n\n"
        "Nourriture trouvee :\n" +
        std::to_string(static_cast<long long>(foodFound)) + " unites\n\n"
        "Reine : " + (queenAlive ? "vivante" : "morte") + "\n";

    infoText.setString(info);
    window.draw(infoText);
}

void feedColonyDaily(Colony& colony, std::unique_ptr<Queen>& queen) {
    if (queen && !queen->consumeFood(&colony)) {
        queen.reset();
    }

    auto& ants = colony.getAnts();
    for (auto ant = ants.begin(); ant != ants.end();) {
        if ((*ant)->consumeFood(&colony)) {
            ++ant;
            continue;
        }

        if (Cell* cell = (*ant)->getCurrentCell()) {
            cell->decrementAnts();
        }
        ant = ants.erase(ant);
    }
}

void ageAndRemoveAnts(
    Field& field,
    Colony& colony,
    std::unordered_set<const Food*>& discoveredFood,
    double& foodFound
) {
    auto& ants = colony.getAnts();
    for (auto ant = ants.begin(); ant != ants.end();) {
        (*ant)->executeAction(field);

        if (const auto* food = dynamic_cast<const Food*>((*ant)->getCurrentCell())) {
            if (discoveredFood.insert(food).second) {
                foodFound += food->getUnits();
            }
        }

        if ((*ant)->getLifeTime() >= antLifespanHours) {
            if (Cell* cell = (*ant)->getCurrentCell()) {
                cell->decrementAnts();
            }
            ant = ants.erase(ant);
        } else {
            ++ant;
        }
    }
}

struct AntCounts {
    std::size_t total = 0;
    std::size_t queen = 0;
    std::size_t workers = 0;
    std::size_t scouts = 0;
    std::size_t soldiers = 0;
    std::size_t slavers = 0;
};

AntCounts countAnts(Colony& colony, bool queenAlive) {
    AntCounts counts;
    counts.queen = queenAlive ? 1 : 0;
    for (const auto& ant : colony.getAnts()) {
        if (dynamic_cast<const Scout*>(ant.get())) {
            ++counts.scouts;
        } else if (dynamic_cast<const Worker*>(ant.get())) {
            ++counts.workers;
        } else if (dynamic_cast<const Soldier*>(ant.get())) {
            ++counts.soldiers;
        } else if (dynamic_cast<const Slaver*>(ant.get())) {
            ++counts.slavers;
        }
    }
    counts.total = colony.getAnts().size() + counts.queen;
    return counts;
}

bool writeEvolutionRow(
    std::ofstream& output,
    Colony& colony,
    int totalHours,
    double foodFound,
    bool queenAlive
) {
    const AntCounts counts = countAnts(colony, queenAlive);
    output << totalHours << ' '
           << counts.total << ' '
           << counts.queen << ' '
           << counts.workers << ' '
           << counts.scouts << ' '
           << counts.soldiers << ' '
           << counts.slavers << ' '
           << std::fixed << std::setprecision(3)
           << colony.getFoodUnits() << ' '
           << foodFound << '\n';
    return static_cast<bool>(output);
}

} // namespace

int main() {
    std::ofstream evolutionFile("evolution.txt", std::ios::trunc);
    if (!evolutionFile) {
        std::cerr << "Erreur : impossible d'ouvrir evolution.txt en ecriture." << std::endl;
        return 1;
    }
    evolutionFile << "# heure total reine ouvrieres eclaireuses soldats esclavagistes "
                     "stock_colonie nourriture_recoltee\n";

    Field field = Field::createField(210, 201);
    Colony* colony = field.getColony();

    // Configure la fenetre et les dimensions de la carte.
    sf::RenderWindow window(
        sf::VideoMode(mapWidth + panelWidth, mapHeight),
        "Fourmiliere"
    );
    window.setVerticalSyncEnabled(true);

    // Ajoute une eclaireuse initiale a la colonie.
    auto scout = std::make_unique<Scout>();
    scout->setCurrentCell(colony);
    scout->setAction(std::make_shared<ScoutMove>());
    colony->addAnt(std::move(scout));

    // La reine reste hors de la liste des fourmis et produit les nouvelles fourmis.
    auto queen = std::make_unique<Queen>();
    queen->setCurrentCell(colony);

    if (!writeEvolutionRow(evolutionFile, *colony, 0, 0.0, true)) {
        std::cerr << "Erreur : impossible d'initialiser evolution.txt." << std::endl;
        return 1;
    }
    evolutionFile.flush();
    if (!evolutionFile) {
        std::cerr << "Erreur : impossible d'initialiser evolution.txt." << std::endl;
        return 1;
    }

    const float cellWidth = static_cast<float>(mapWidth) / field.getWidth();
    const float cellHeight = static_cast<float>(mapHeight) / field.getHeight();
    sf::RectangleShape cellShape;
    cellShape.setSize(sf::Vector2f(cellWidth - 1.0f, cellHeight - 1.0f));
    sf::VertexArray fieldVertices = createFieldVertices(field, cellWidth, cellHeight);

    // Charge la police utilisee dans le panneau d'informations.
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

    int totalHours = 0;
    double foodFound = 0.0;
    std::unordered_set<const Food*> discoveredFood;
    int simulationStepsPerFrame = 1;

    // Chaque tour de boucle represente une heure de simulation.
    while (window.isOpen()) {
        processEvents(window, simulationStepsPerFrame);
        if (!window.isOpen()) {
            break;
        }

        for (int step = 0; step < simulationStepsPerFrame; ++step) {
            ++totalHours;
            field.expandColonyIfNeeded();

            //scout->executeAction(field);

            // La reine cesse de produire des fourmis apres dix ans.
            if (totalHours >= queenLifespanHours) {
                queen.reset();
            }

            // Une journee de simulation correspond a 24 tours.
            if (totalHours % hoursPerDay == 0) {
                feedColonyDaily(*colony, queen);
                field.updatePheromones();
                Colony* colony = field.getColony();
                if (queen) {
                    if (Cell* spawnCell = field.getAvailableColonyCell()) {
                        colony->addAnt(queen->createAnt(spawnCell));
                        colony->addAnt(queen->createAnt(spawnCell));
                    }
                }

            }
            // Les fourmis meurent apres deux ans et les ressources visitees sont comptabilisees.
            ageAndRemoveAnts(field, *colony, discoveredFood, foodFound);
            if (!writeEvolutionRow(
                    evolutionFile,
                    *colony,
                    totalHours,
                    foodFound,
                    static_cast<bool>(queen))) {
                std::cerr << "Erreur : impossible de mettre a jour evolution.txt." << std::endl;
                window.close();
                return 1;
            }
        }
        evolutionFile.flush();
        if (!evolutionFile) {
            std::cerr << "Erreur : impossible de mettre a jour evolution.txt." << std::endl;
            window.close();
            return 1;
        }

        // Dessine la carte, les fourmis et les informations de simulation.
        window.clear(sf::Color(30, 30, 30));
        drawField(window, field, fieldVertices);
        drawAnts(window, *colony, cellShape, cellWidth, cellHeight, queen.get());
        drawPanel(
            window,
            infoText,
            *colony,
            totalHours,
            foodFound,
            static_cast<bool>(queen),
            simulationStepsPerFrame
        );
        drawAntLegend(window, font);
        window.display();
    }

    return 0;
}
