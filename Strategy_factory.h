//Strategy_factory.h
#ifndef STRATEGY_FACTORY_H
#define STRATEGY_FACTORY_H

#include <memory>
#include <map>
#include <string>
#include <vector>
#include "Strategy.h"

// Фабрика стратегий: хранит прототипы и создаёт их копии
class StrategyFactory {
private:
    // Ключ — имя стратегии, значение — прототип (unique_ptr)
    std::map<std::string, std::unique_ptr<Strategy>> prototypes;

public:
    StrategyFactory() = default;

    // Запрещаем копирование
    StrategyFactory(const StrategyFactory&) = delete;
    StrategyFactory& operator=(const StrategyFactory&) = delete;

    // Добавление новой стратегии в фабрику
    void add(const std::string& name, std::unique_ptr<Strategy> strategy) {
        prototypes[name] = std::move(strategy);
    }

    // Создание копии стратегии по имени
    std::unique_ptr<Strategy> create(const std::string& name) const {
        auto it = prototypes.find(name);
        if (it != prototypes.end()) {
            return it->second->clone();
        }
        return nullptr;
    }

    // Получение списка всех зарегистрированных стратегий
    std::vector<std::string> getAvailableStrategies() const {
        std::vector<std::string> names;
        for (const auto& [name, _] : prototypes) {
            names.push_back(name);
        }
        return names;
    }

    // Загружаем конфиги для всех стратегий (по умолчанию ищем в папке configs)
    void loadAllConfigs(const std::string& configDir = "configs") const {
        for (const auto& [name, proto] : prototypes) {
            std::string path = configDir + "/" + name + ".cfg";
            proto->loadConfig(path);
        }
    }
};

#endif // STRATEGY_FACTORY_H
