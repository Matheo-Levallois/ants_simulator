#include "Field.hpp"
#include <iostream>

int main() {
    Field terrain = Field::createField(211, 201);

    std::cout << "Legende : C = Colonie, # = Obstacle, F = Nourriture, . = Vide\n\n";
    terrain.display();

    return 0;
} 