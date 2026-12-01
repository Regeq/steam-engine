#include <iostream>
#include <engine.hpp>

int main() {
    Engine myEngine;

    std::cout << "Engine initialized: " << myEngine.getSpecs().name << " (" << myEngine.getSpecs().power << " W)\n";

    return 0;
}