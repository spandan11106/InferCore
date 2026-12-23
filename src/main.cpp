#include "loading/load.hpp"
#include <iostream>

int main() {
    LoadedModel model = loadModel("");

    std::cout << "Metadata: " << model.metadata << "\n";
    std::cout << "Weights count: " << model.weights.size() << "\n";

    return 0;
}
