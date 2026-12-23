#include "../../src/loading/load.hpp"
#include <cassert>
#include <cmath>
#include <iostream>

int main() {
    try {
        LoadedModel model = loadModel("test_model.safetensors");

        std::cout << "Metadata: " << model.metadata << "\n";
        std::cout << "Float count: " << model.weights.size() << "\n";

        for (size_t i = 0; i < model.weights.size(); ++i) {
            std::cout << "weights[" << i << "] = " << model.weights[i] << "\n";
        }

        assert(model.weights.size() == 4);
        assert(std::abs(model.weights[0] - 1.5f) < 1e-6f);
        assert(std::abs(model.weights[1] - (-2.25f)) < 1e-6f);
        assert(std::abs(model.weights[2] - 3.75f) < 1e-6f);
        assert(std::abs(model.weights[3] - 42.0f) < 1e-6f);

        std::cout << "All assertions passed\n";
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    return 0;
}
