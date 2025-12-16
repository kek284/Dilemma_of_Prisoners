//Simulator.h
#ifndef SIMULATOR_H
#define SIMULATOR_H
// конфиги для всех стратегий, считывание матрицы и убрать в турнирно вывод быстрый режим
#include "Strategy.h"
#include "game_matrix.h"
#include <vector>
#include <iostream>
#include <string>
#include <memory>

class Simulator {
private:
    std::string mode;
    std::vector<std::unique_ptr<Strategy>> players;
    std::vector<std::vector<char>> histories;
    std::vector<int> scores;
    GameMatrix matrix;

public:
    // Конструктор
    Simulator(std::unique_ptr<Strategy> p1,
              std::unique_ptr<Strategy> p2,
              std::unique_ptr<Strategy> p3,
              const std::string& game_mode = "detailed",
              const std::string& matrixFile = "")
        : mode(game_mode), histories(3), scores(3, 0) {
        players.push_back(std::move(p1)); // Перемещаем стратегии в вектор players
        players.push_back(std::move(p2));
        players.push_back(std::move(p3));

        // Загрузим матрицу, если указан файл
        if (!matrixFile.empty()) {
            matrix.loadFromFile(matrixFile);
        }
    }

    // Основной метод игры
    void playGame(int rounds) {
        if (mode == "detailed") {
            detailedMode(rounds);
        } else if (mode == "fast") {
            fastMode(rounds);  // здесь выводим "БЫСТРЫЙ РЕЖИМ"
        } else if (mode == "tournament") {
            std::cout << "=== ТУРНИР ===" << std::endl;
            fastMode(rounds, true); // silent=true, чтобы не печатать "БЫСТРЫЙ РЕЖИМ"
        }
    }
    

    // Геттер для очков
    std::vector<int> getScores() const { return scores; }

private:
    // Детализированный режим
    void detailedMode(int rounds) {
        std::cout << "=== РЕЖИМ С ДЕТАЛИЗАЦИЕЙ ===" << std::endl;
        std::cout << "Нажмите Enter для следующего хода, 'quit' для выхода" << std::endl;

        for (int i = 0; i < rounds; i++) {
            std::cout << "\nРаунд №" << (i + 1) << ": ";

            std::string input;
            std::getline(std::cin, input);

            if (input == "quit") {
                std::cout << "Игра была прервана" << std::endl;
                break;
            }
            playRound(true); // true - флаг что надо показывать детали игры
        }
        showResults();
    }

    // Быстрый режим
    void fastMode(int rounds, bool silent = false) {
        if (silent) std::cout << "=== БЫСТРЫЙ РЕЖИМ ===" << std::endl;
        for (int i = 0; i < rounds; i++) {
            playRound(false);
        }
        showResults();
    }

    // Один раунд игры
    void playRound(bool show_details) {
        std::vector<char> decisions(3);

        // Получаем выборы 3х игроков
        for (int i = 0; i < 3; i++) {
            decisions[i] = players[i]->makeDecision(
                histories[i],
                histories[(i + 1) % 3],
                histories[(i + 2) % 3]
            );
        }

        // Сохраняем решения в историю
        for (int i = 0; i < 3; i++) {
            histories[i].push_back(decisions[i]);
        }

        // Считаем очки за раунд
        std::vector<int> round_scores = matrix.getScores(
            decisions[0],
            decisions[1],
            decisions[2]
        );

        // Обновляем общий счет
        for (int i = 0; i < 3; i++) {
            scores[i] += round_scores[i];
        }

        if (show_details) {
            std::cout << "Решения: "
                      << decisions[0] << " "
                      << decisions[1] << " "
                      << decisions[2] << " | ";

            std::cout << "Очки за раунд: "
                      << round_scores[0] << " "
                      << round_scores[1] << " "
                      << round_scores[2] << " | ";

            std::cout << "Общие очки: "
                      << scores[0] << " "
                      << scores[1] << " "
                      << scores[2] << std::endl;
        }
    }

    // Показать результаты
    void showResults() {
        std::cout << "\n=== ФИНАЛЬНЫЕ РЕЗУЛЬТАТЫ ===" << std::endl;
        for (int i = 0; i < 3; i++) {
            std::cout << players[i]->getName()
                      << " набрал " << scores[i]
                      << " очков" << std::endl;
        }

        int winner = 0;
        for (int i = 1; i < 3; i++) {
            if (scores[i] > scores[winner]) {
                winner = i;
            }
        }
        std::cout << "\nПОБЕДИТЕЛЬ: " << players[winner]->getName()
                  << " (" << scores[winner] << " очков)" << std::endl;
    }
};

#endif // SIMULATOR_H