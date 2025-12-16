#ifndef STRATEGY_FACTORY_H
#define STRATEGY_FACTORY_H

#include <memory>
#include <map>
#include <string>
#include <vector>
#include "Strategy.h"  

class Strategyfactory {
    private:
        std::map<std::string, std::unique_ptr<Strategy>> prototypes; //ключ - имя значение - указ на обьект прототип стратегии

    public:
    //добавляем стратегию по имени
        void add(const std::string& name, std::unique_ptr<Strategy> st) {
        prototypes[name] = move(st);
        } //регистрация стратегии в фабрике
    //создаем копию стртаегии 
    std::unique_ptr<Strategy> create(const std::string& name) {
        auto term = prototypes.find(name);
        if (term != prototypes.end()) { //то есть если имя нашлось 
            return term->second->clone();
        }
        return nullptr;
    }
    // Метод для получения списка всех доступных стратегий
    std::vector<std::string> getAvailableStrategies() {
        std::vector<std::string> names;
        for (const auto& pair : prototypes) {
            names.push_back(pair.first);
        }
        return names;
    }
    void registerAllStrategies(Strategyfactory& factory);

};

#endif
