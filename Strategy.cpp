//Strategy.cpp
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <random>
#include "Strategy.h"
#include "Strategy_factory.h"  // добавляем



class Strategy_1_Only_Coop;
class Strategy_2_Only_Deser;
class Strategy_3_Tit_For_Tat;
class Strategy_4_Tit_For_two_Tats;
class Strategy_5_Random;
class Strategy_6_Haha_Stupid_People;
using namespace std;

class Strategy_1_Only_Coop : public Strategy {
public:
    string getName() const override {
        return "allc";
    } 
    
    char makeDecision(const vector<char>& myHistory,
        const vector<char>& opp1History, 
        const vector<char>& opp2History) override {
        return 'C';
    }
    
    unique_ptr<Strategy> clone() const override {
        return std::unique_ptr<Strategy>(new Strategy_1_Only_Coop());
    }
};

class Strategy_2_Only_Deser : public Strategy {
public:
    string getName() const override {
        return "alld";
    }
    
    char makeDecision(const vector<char>& myHistory,
        const vector<char>& opp1History, 
        const vector<char>& opp2History) override {
        return 'D';
    }
    
    unique_ptr<Strategy> clone() const override {
        return std::unique_ptr<Strategy>(new Strategy_2_Only_Deser());
    }
};

class Strategy_3_Tit_For_Tat : public Strategy {
public: 
    string getName() const override {
        return "Tit_For_Tat";
    }
    
    char makeDecision(const vector<char>& myHistory,
        const vector<char>& opp1History, 
        const vector<char>& opp2History) override {
        if (opp1History.empty() || opp2History.empty()) {
            return 'C';
        }
        if (opp1History.back() == 'D' || opp2History.back() == 'D') {
            return 'D';
        } 
        return 'C';
    }
    
    unique_ptr<Strategy> clone() const override {
        return std::unique_ptr<Strategy>(new Strategy_3_Tit_For_Tat());
    }
};

class Strategy_4_Tit_For_two_Tats : public Strategy {
public:
    string getName() const override {
        return "Tit_For_Two_Tats";
    }

    char makeDecision(const vector<char>& myHistory,
        const vector<char>& opp1History, 
        const vector<char>& opp2History) override {
        if (opp1History.size() < 2 || opp2History.size() < 2) {
            return 'C';
        }
        
        if ((opp1History[opp1History.size() - 2] == 'D' && opp1History.back() == 'D') ||
            (opp2History[opp2History.size() - 2] == 'D' && opp2History.back() == 'D')) {
            return 'D';
        } 
        return 'C';
    }
    
    unique_ptr<Strategy> clone() const override {
        return std::unique_ptr<Strategy>(new Strategy_4_Tit_For_two_Tats());
    }
};

class Strategy_5_Random : public Strategy {
private: 
    random_device rd;  
    mt19937 gen;
    uniform_int_distribution<> dist;
    
public: 
    Strategy_5_Random() : gen(rd()), dist(1, 2) {}

    string getName() const override {
        return "Randomik";
    }
    
    char makeDecision(const vector<char>& myHistory,
        const vector<char>& opp1History, 
        const vector<char>& opp2History) override {
        if (dist(gen) == 1) {
            return 'D';
        }
        return 'C';
    }
    
    unique_ptr<Strategy> clone() const override {
        return std::unique_ptr<Strategy>(new Strategy_5_Random());
    }
};

class Strategy_6_Haha_Stupid_People : public Strategy {
private:
    int round = 0;
    int start_analyze_round;
    double thresold_of_stupid;
    int min_round_for_analyze;
    int how_match_rounds_using_lox;
    bool is_using_lox = false;
    int counter_round_using_lox = 0;

public: 
    Strategy_6_Haha_Stupid_People() {
        start_analyze_round = 10;
        thresold_of_stupid = 0.95;
        min_round_for_analyze = 5;
        how_match_rounds_using_lox = 5;
    }

    string getName() const override {
        return "Haha_Stupid_People";
    }

    void loadConfig(const string& configPath) override {
        ifstream configFile(configPath);
        if (!configFile.is_open()) {
            return;
        }

        string line;
        while (getline(configFile, line)) {
            size_t delimiterPos = line.find('=');
            if (delimiterPos != string::npos) {
                string key = line.substr(0, delimiterPos);
                string value = line.substr(delimiterPos + 1);
                
                if (key == "start_analyze_round") {
                    start_analyze_round = stoi(value);
                } else if (key == "thresold_of_stupid") {
                    thresold_of_stupid = stod(value);
                } else if (key == "min_round_for_analyze") {
                    min_round_for_analyze = stoi(value);
                } else if (key == "how_match_rounds_using_lox") {
                    how_match_rounds_using_lox = stoi(value);
                }
            }
        }
    }

    char makeDecision(const vector<char>& myHistory,
                     const vector<char>& opp1History, 
                     const vector<char>& opp2History) override {
        
        round++;

        if (is_using_lox) {
            counter_round_using_lox++;
            if (counter_round_using_lox >= how_match_rounds_using_lox) {
                is_using_lox = false;
                counter_round_using_lox = 0;
            } else {
                return 'D';
            }
        }

        if (round <= start_analyze_round) {
            return 'C';
        }

        if (opp1History.size() < min_round_for_analyze || 
            opp2History.size() < min_round_for_analyze) {
            return 'C';
        }

        auto prob1 = getProbabilityOfC(opp1History, myHistory, opp2History);
        auto prob2 = getProbabilityOfC(opp2History, myHistory, opp1History);
        
        bool is_opp1_lox = isStupidPeople(prob1);
        bool is_opp2_lox = isStupidPeople(prob2);
        
        if (is_opp1_lox && is_opp2_lox) {
            is_using_lox = true;
            counter_round_using_lox = 0;
            return 'D';
        }
        
        return 'C';
    }

private:
    vector<double> getProbabilityOfC(const vector<char>& targetHistory,
                                    const vector<char>& other1History,
                                    const vector<char>& other2History) {
        vector<int> counts(3, 0);
        vector<int> cooperates(3, 0);
        
        for (size_t i = 1; i < targetHistory.size(); ++i) {
            char opp1_prev = other1History[i-1];
            char opp2_prev = other2History[i-1];
            
            int situation_type = 0;
            if (opp1_prev == 'C') situation_type++;
            if (opp2_prev == 'C') situation_type++;
            
            counts[situation_type]++;
            if (targetHistory[i] == 'C') {
                cooperates[situation_type]++;
            }
        }
        
        vector<double> probabilities(3, -1.0);
        for (int i = 0; i < 3; ++i) {
            if (counts[i] > 0) {
                probabilities[i] = (double)cooperates[i] / counts[i];
            }
        }
        
        return probabilities;
    }
    
    bool isStupidPeople(const vector<double>& probabilities) {
        for (double prob : probabilities) {
            if (prob != -1.0 && prob < thresold_of_stupid) {
                return false;
            }
        }
        return true;
    }
    
    void reset() override {
        round = 0;
        is_using_lox = false;
        counter_round_using_lox = 0;
    }

    unique_ptr<Strategy> clone() const override {
        return std::unique_ptr<Strategy>(new Strategy_6_Haha_Stupid_People());
    }

 
};

#include "Strategy_factory.h"  

void registerAllStrategies(StrategyFactory& factory) {
    factory.add("allc", std::unique_ptr<Strategy>(new Strategy_1_Only_Coop()));
    factory.add("alld", std::unique_ptr<Strategy>(new Strategy_2_Only_Deser()));
    factory.add("tft", std::unique_ptr<Strategy>(new Strategy_3_Tit_For_Tat()));
    factory.add("tft2", std::unique_ptr<Strategy>(new Strategy_4_Tit_For_two_Tats()));
    factory.add("random", std::unique_ptr<Strategy>(new Strategy_5_Random()));
    factory.add("haha", std::unique_ptr<Strategy>(new Strategy_6_Haha_Stupid_People()));
}

