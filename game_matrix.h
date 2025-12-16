//game_matrix.h
#ifndef GAME_MATRIX_H
#define GAME_MATRIX_H

#include <map>
#include <string>
#include <vector>

class GameMatrix {
private:
    std::map<std::string, std::vector<int>> matrix;  

public:
    GameMatrix() { setupDefaultMatrix(); }
    bool loadFromFile(const std::string& filename);
    void setupDefaultMatrix() {
        matrix["CCC"] = {7, 7, 7};
        matrix["CCD"] = {3, 3, 9};
        matrix["CDC"] = {3, 9, 3};
        matrix["DCC"] = {9, 3, 3};
        matrix["CDD"] = {0, 5, 5};
        matrix["DCD"] = {5, 0, 5};
        matrix["DDC"] = {5, 5, 0};
        matrix["DDD"] = {1, 1, 1};
    }

    std::vector<int> getScores(char c1, char c2, char c3) {
        std::string key = std::string() + c1 + c2 + c3;
        auto it = matrix.find(key);
        if (it != matrix.end()) {
            return it->second;
        }
        return {0, 0, 0};
    }
};
#endif