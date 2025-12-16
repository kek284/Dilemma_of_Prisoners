//GameMatrix.cpp
#include "game_matrix.h"
#include <fstream>
#include <sstream>
#include <iostream>

bool GameMatrix::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Не удалось открыть файл матрицы: " << filename << std::endl;
        return false;
    }

    matrix.clear();

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::istringstream iss(line);
        std::string key;
        int v1, v2, v3;
        if (!(iss >> key >> v1 >> v2 >> v3)) continue;
        matrix[key] = {v1, v2, v3};
    }
    return true;
}
