#include "Field.hpp"
#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>


int main() {
    Field field = Field::createField(210, 201);

    std::cout << "Field \n\n";
    field.display();

    return 0;
}