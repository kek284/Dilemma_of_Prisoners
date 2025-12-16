//main_fixed.cpp
#include "command_line.h"
#include "Strategy_factory.h"
#include "Strategy_registration.h"
#include "Simulator.h"
#include <iostream>
#include <memory>
#include <vector>
#include <map>
#include <algorithm>

// Простой турнирный класс
class SimpleTournament {
private:
    StrategyFactory& factory;
    std::vector<std::string> strategies;
    int rounds;
    
public:
    SimpleTournament(StrategyFactory& f, const std::vector<std::string>& s, int r)
        : factory(f), strategies(s), rounds(r) {}
    
    void run() {
        std::map<std::string, int> scores;
        
        // Инициализируем счет
        for (const auto& s : strategies) {
            scores[s] = 0;
        }
        
        std::cout << "\n=== ТУРНИР ===" << std::endl;
        std::cout << "Участники: ";
        for (const auto& s : strategies) {
            std::cout << s << " ";
        }
        std::cout << std::endl;
        std::cout << "Раундов в каждой игре: " << rounds << std::endl;
        
        int game_num = 1;
        // Перебираем тройки
        for (size_t i = 0; i < strategies.size(); i++) {
            for (size_t j = i + 1; j < strategies.size(); j++) {
                for (size_t k = j + 1; k < strategies.size(); k++) {
                    std::cout << "\n--- Игра " << game_num++ << " ---" << std::endl;
                    std::cout << strategies[i] << " vs " 
                              << strategies[j] << " vs " 
                              << strategies[k] << std::endl;
                    
                    auto s1 = factory.create(strategies[i]);
                    auto s2 = factory.create(strategies[j]);
                    auto s3 = factory.create(strategies[k]);
                    //проверяем что создалось
                    if (s1 && s2 && s3) {
                        Simulator game(std::move(s1), std::move(s2), std::move(s3), "fast");
                        game.playGame(rounds);
                        
                        auto game_scores = game.getScores();
                        //добавляем очки к общ зачечу всех стратегий
                        scores[strategies[i]] += game_scores[0];
                        scores[strategies[j]] += game_scores[1];
                        scores[strategies[k]] += game_scores[2];
                        
                        std::cout << "Результат: " 
                                  << strategies[i] << "=" << game_scores[0] << ", "
                                  << strategies[j] << "=" << game_scores[1] << ", "
                                  << strategies[k] << "=" << game_scores[2] << std::endl;
                    }
                }
            }
        }
        
        std::cout << "\n=== ФИНАЛЬНЫЕ РЕЗУЛЬТАТЫ ТУРНИРА ===" << std::endl;
        // Сортируем по очкам
        std::vector<std::pair<std::string, int>> sorted_results;
        for (const auto& pair : scores) {
            sorted_results.push_back(pair);
        }
        
        std::sort(sorted_results.begin(), sorted_results.end(),
                  [](const auto& a, const auto& b) {
                      return a.second > b.second;
                  });
        
        int place = 1;
        for (const auto& [name, score] : sorted_results) {
            std::cout << place << ". " << name << ": " << score << " очков";
            if (place == 1) {
                std::cout << " Победа";
            }
            std::cout << std::endl;
            place++;
        }
    }
};

int main(int argc, char* argv[]) {
    CommandLine cmd;
    cmd.parse(argc, argv);
    
    if (cmd.strategies.size() < 3) {
        std::cout << "Ошибка: нужно минимум 3 стратегии!" << std::endl;
        cmd.printUsage();
        return 1;
    }
    
    std::cout << "=== ЗАПУСК ИГРЫ ===" << std::endl;
    std::cout << "Режим: " << cmd.mode << std::endl;
    std::cout << "Шагов: " << cmd.steps << std::endl;
    std::cout << "Стратегии: ";
    for (const auto& s : cmd.strategies) {
        std::cout << s << " ";
    }
    std::cout << std::endl;
    
    // Создаем фабрику
    StrategyFactory factory;
    
    registerAllStrategies(factory);
    factory.loadAllConfigs("configs"); // прогружаем конфиги

    // Проверяем режим
    if (cmd.mode == "tournament" || cmd.strategies.size() > 3) {
        SimpleTournament tournament(factory, cmd.strategies, cmd.steps);
        tournament.run();
    } else {
        //создаем стратегии из имен
        auto s1 = factory.create(cmd.strategies[0]);
        auto s2 = factory.create(cmd.strategies[1]);
        auto s3 = factory.create(cmd.strategies[2]);
        
        if (!s1 || !s2 || !s3) {
            std::cout << "Ошибка: не удалось создать стратегии!" << std::endl;
            return 1;
        }
        

         // Загружаем конфигурационные файлы
         s1->loadConfig("configs/" + cmd.strategies[0] + ".config");
         s2->loadConfig("configs/" + cmd.strategies[1] + ".config");
         s3->loadConfig("configs/" + cmd.strategies[2] + ".config");
        std::cout << "\n=== НАЧАЛО ИГРЫ ===" << std::endl;
        std::cout << "Играют: " << s1->getName() << " vs " 
                  << s2->getName() << " vs " << s3->getName() << std::endl;
        
        // Создаем симулятор
        Simulator simulator(std::move(s1), std::move(s2), std::move(s3), cmd.mode, cmd.matrix_file);
        
        // Запускаем игру
        simulator.playGame(cmd.steps);
    }
    
    return 0;
}