//tournament.h
#ifndef TOURNAMENT_H
#define TOURNAMENT_H

#include "Strategy_factory.h"
#include "Simulator.h"
#include <vector>
#include <map>
#include <algorithm>
#include <iostream>

class Tournament {
private:
    Strategyfactory& factory;  // ← Strategyfactory, а не Strategyfactory!
    std::vector<std::string> all_strategies;
    std::map<std::string, int> total_scores;
    int rounds_per_game;
    int game_count;

public:
    Tournament(Strategyfactory& fact,  // ← Strategyfactory!
               const std::vector<std::string>& strategies, 
               int rounds = 10)
        : factory(fact), 
          all_strategies(strategies), 
          rounds_per_game(rounds),
          game_count(0) {
        
        for (const auto& name : all_strategies) {
            total_scores[name] = 0;
        }
    }

    void run() {
        std::cout << "=== НАЧАЛО ТУРНИРА ===" << std::endl;
        std::cout << "Участники: ";
        for (const auto& name : all_strategies) {
            std::cout << name << " ";
        }
        std::cout << std::endl;
        std::cout << "Количество раундов в каждой игре: " << rounds_per_game << std::endl << std::endl;
        
        // Перебираем все уникальные тройки
        for (std::size_t i = 0; i < all_strategies.size(); i++) {
            for (std::size_t j = i + 1; j < all_strategies.size(); j++) {
                for (std::size_t k = j + 1; k < all_strategies.size(); k++) {
                    game_count++;
                    playTripleGame(all_strategies[i], 
                                  all_strategies[j], 
                                  all_strategies[k], 
                                  game_count);
                }
            }
        }
        
        showFinalResults();
    }

private:
    void playTripleGame(const std::string& s1, 
                       const std::string& s2, 
                       const std::string& s3,
                       int game_number) {
        
        std::cout << "Игра " << game_number << ": " 
                  << s1 << " vs " << s2 << " vs " << s3 << std::endl;
        
        auto p1 = factory.create(s1);
        auto p2 = factory.create(s2);
        auto p3 = factory.create(s3);
        
        if (!p1 || !p2 || !p3) {
            std::cout << "Ошибка создания стратегий!" << std::endl;
            return;
        }
        
        // Загружаем конфиги
        p1->loadConfig("configs/" + s1 + ".config");
        p2->loadConfig("configs/" + s2 + ".config");
        p3->loadConfig("configs/" + s3 + ".config");
        
        // Создаем симулятор и играем в fast режиме
        Simulator simulator(std::move(p1), std::move(p2), std::move(p3), "fast");
        simulator.playGame(rounds_per_game, true);
        
        // Получаем результаты
        auto scores = simulator.getScores();
        
        // Добавляем к общему зачету
        total_scores[s1] += scores[0];
        total_scores[s2] += scores[1];
        total_scores[s3] += scores[2];
        
        std::cout << "Результат: " 
                  << s1 << "=" << scores[0] << ", "
                  << s2 << "=" << scores[1] << ", "
                  << s3 << "=" << scores[2] << std::endl << std::endl;
    }
    
    void showFinalResults() {
        std::cout << "=== ФИНАЛЬНЫЕ РЕЗУЛЬТАТЫ ТУРНИРА ===" << std::endl;
        
        // Сортируем по очкам
        std::vector<std::pair<std::string, int>> sorted_results;
        for (const auto& pair : total_scores) {  // ← ИСПРАВИЛ structured bindings
            sorted_results.emplace_back(pair.first, pair.second);
        }
        
        std::sort(sorted_results.begin(), sorted_results.end(),
             [](const auto& a, const auto& b) {
                 return a.second > b.second;
             });
        
        // Выводим таблицу
        int place = 1;
        for (const auto& pair : sorted_results) {  // ← ИСПРАВИЛ structured bindings
            std::cout << place << ". " << pair.first << ": " << pair.second << " очков";
            if (place == 1) {
                std::cout << " 🏆";
            }
            std::cout << std::endl;
            place++;
        }
        
        if (!sorted_results.empty()) {
            std::cout << "\nПОБЕДИТЕЛЬ ТУРНИРА: " << sorted_results[0].first << "!" << std::endl;
        }
    }
};

#endif