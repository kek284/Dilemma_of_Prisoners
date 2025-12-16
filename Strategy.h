//Stratehy.h
#ifndef STRATEGY_H
#define STRATEGY_H

#include <vector>
#include <string>
#include <iostream>
#include <memory>

class Strategy {
public:
    virtual ~Strategy() = default;
    virtual char makeDecision(const std::vector<char>& myHistory,
        const std::vector<char>& opp1History, const std::vector<char>& opp2History) = 0;
    
    virtual std::string getName() const = 0;
    virtual void loadConfig(const std::string& configPath) {}
    virtual void reset() {}

    virtual std::unique_ptr<Strategy> clone() const = 0;
};

#endif