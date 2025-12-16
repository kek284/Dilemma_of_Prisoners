#include "Simulator.h"
#include "Strategy.h"
#include <gtest/gtest.h>
#include <memory>
#include <vector>

// Тестовая стратегия для тестов
class TestStrategy : public Strategy {
private:
    char choice;
public:
    TestStrategy(char c) : choice(c) {}
    
    std::string getName() const override { return "Test"; }
    
    char makeDecision(const std::vector<char>& myHistory,
                      const std::vector<char>& opp1History,
                      const std::vector<char>& opp2History) override {
        return choice;
    }
    
    std::unique_ptr<Strategy> clone() const override {
        return std::make_unique<TestStrategy>(choice);
    }
};

// Тестовая стратегия с историей
class HistoryTrackingStrategy : public Strategy {
private:
    std::vector<char> decisions;
    int callCount = 0;
public:
    HistoryTrackingStrategy(std::vector<char> dec) : decisions(dec) {}
    
    std::string getName() const override { return "HistoryTracker"; }
    
    char makeDecision(const std::vector<char>& myHistory,
                      const std::vector<char>& opp1History,
                      const std::vector<char>& opp2History) override {
        if (callCount < decisions.size()) {
            return decisions[callCount++];
        }
        return 'C'; // по умолчанию
    }
    
    std::unique_ptr<Strategy> clone() const override {
        return std::make_unique<HistoryTrackingStrategy>(decisions);
    }
};

// 1. Тест создания симулятора
TEST(SimulatorTests, SimulatorCreation) {
    auto s1 = std::make_unique<TestStrategy>('C');
    auto s2 = std::make_unique<TestStrategy>('C');
    auto s3 = std::make_unique<TestStrategy>('C');
    
    Simulator simulator(std::move(s1), std::move(s2), std::move(s3), "fast");
    
    // Проверяем начальные очки
    auto scores = simulator.getScores();
    EXPECT_EQ(scores.size(), 3);
    EXPECT_EQ(scores[0], 0);
    EXPECT_EQ(scores[1], 0);
    EXPECT_EQ(scores[2], 0);
}

// 2. Тест - все сотрудничают один раунд
TEST(SimulatorTests, AllCooperateOneRound) {
    auto s1 = std::make_unique<TestStrategy>('C');
    auto s2 = std::make_unique<TestStrategy>('C');
    auto s3 = std::make_unique<TestStrategy>('C');
    
    Simulator simulator(std::move(s1), std::move(s2), std::move(s3), "fast");
    simulator.playGame(1);
    
    // CCC => 7,7,7
    auto scores = simulator.getScores();
    EXPECT_EQ(scores[0], 7);
    EXPECT_EQ(scores[1], 7);
    EXPECT_EQ(scores[2], 7);
}

// 3. Тест - все предают один раунд
TEST(SimulatorTests, AllDefectOneRound) {
    auto s1 = std::make_unique<TestStrategy>('D');
    auto s2 = std::make_unique<TestStrategy>('D');
    auto s3 = std::make_unique<TestStrategy>('D');
    
    Simulator simulator(std::move(s1), std::move(s2), std::move(s3), "fast");
    simulator.playGame(1);
    
    // DDD => 1,1,1
    auto scores = simulator.getScores();
    EXPECT_EQ(scores[0], 1);
    EXPECT_EQ(scores[1], 1);
    EXPECT_EQ(scores[2], 1);
}

// 4. Тест - смешанные стратегии (CCD)
TEST(SimulatorTests, MixedStrategyCCD) {
    auto s1 = std::make_unique<TestStrategy>('C');
    auto s2 = std::make_unique<TestStrategy>('C');
    auto s3 = std::make_unique<TestStrategy>('D');
    
    Simulator simulator(std::move(s1), std::move(s2), std::move(s3), "fast");
    simulator.playGame(1);
    
    // CCD => 3,3,9
    auto scores = simulator.getScores();
    EXPECT_EQ(scores[0], 3);
    EXPECT_EQ(scores[1], 3);
    EXPECT_EQ(scores[2], 9);
}

// 5. Тест - несколько раундов
TEST(SimulatorTests, MultipleRounds) {
    auto s1 = std::make_unique<TestStrategy>('C');
    auto s2 = std::make_unique<TestStrategy>('C');
    auto s3 = std::make_unique<TestStrategy>('C');
    
    Simulator simulator(std::move(s1), std::move(s2), std::move(s3), "fast");
    simulator.playGame(5);  // 5 раундов
    
    // 5 x CCC => 5x7 = 35
    auto scores = simulator.getScores();
    EXPECT_EQ(scores[0], 35);
    EXPECT_EQ(scores[1], 35);
    EXPECT_EQ(scores[2], 35);
}

// 6. Тест - разные режимы симулятора
TEST(SimulatorTests, DifferentModes) {
    auto s1 = std::make_unique<TestStrategy>('C');
    auto s2 = std::make_unique<TestStrategy>('C');
    auto s3 = std::make_unique<TestStrategy>('C');
    
    // Fast mode
    Simulator simulator_fast(std::move(s1), std::move(s2), std::move(s3), "fast");
    simulator_fast.playGame(2);
    
    auto scores_fast = simulator_fast.getScores();
    EXPECT_EQ(scores_fast[0], 14);  // 2 x 7
    
    // Detailed mode 
    auto s4 = std::make_unique<TestStrategy>('C');
    auto s5 = std::make_unique<TestStrategy>('C');
    auto s6 = std::make_unique<TestStrategy>('C');
    
    Simulator simulator_detailed(std::move(s4), std::move(s5), std::move(s6), "detailed");
    // Не запускаем игру, так как detailed требует ввода
}

// 7. Тест - стратегии с историей поведения
TEST(SimulatorTests, StrategiesWithHistory) {
    auto s1 = std::make_unique<HistoryTrackingStrategy>(std::vector<char>{'C', 'D', 'C'});
    auto s2 = std::make_unique<HistoryTrackingStrategy>(std::vector<char>{'C', 'C', 'D'});
    auto s3 = std::make_unique<HistoryTrackingStrategy>(std::vector<char>{'C', 'C', 'C'});
    
    Simulator simulator(std::move(s1), std::move(s2), std::move(s3), "fast");
    simulator.playGame(3);
    
    auto scores = simulator.getScores();
    // Раунд 1: CCC = +7 каждому = 7
    // Раунд 2: DCC = 9,3,3 => 16,10,10
    // Раунд 3: CDD = 0,5,5 => 16,15,15
    EXPECT_GT(scores[0], 0);
    EXPECT_GT(scores[1], 0);
    EXPECT_GT(scores[2], 0);
}

// 8. Тест - проверка имен стратегий через симулятор
TEST(SimulatorTests, StrategyNamesInSimulator) {
    auto s1 = std::make_unique<TestStrategy>('C');
    auto s2 = std::make_unique<TestStrategy>('D');
    auto s3 = std::make_unique<TestStrategy>('C');
    
    Simulator simulator(std::move(s1), std::move(s2), std::move(s3), "fast");
    // Симулятор должен корректно работать с разными стратегиями
    simulator.playGame(1);
    
    auto scores = simulator.getScores();
    EXPECT_EQ(scores.size(), 3);
}

// 9. Тест - граничный случай (0 раундов)
TEST(SimulatorTests, ZeroRounds) {
    auto s1 = std::make_unique<TestStrategy>('C');
    auto s2 = std::make_unique<TestStrategy>('C');
    auto s3 = std::make_unique<TestStrategy>('C');
    
    Simulator simulator(std::move(s1), std::move(s2), std::move(s3), "fast");
    simulator.playGame(0);  
    
    auto scores = simulator.getScores();
    EXPECT_EQ(scores[0], 0);
    EXPECT_EQ(scores[1], 0);
    EXPECT_EQ(scores[2], 0);
}

// 10. Тест - сравнение очков при разных комбинациях
TEST(SimulatorTests, ScoreComparison) {
    // Тест 1: CCD
    auto s1 = std::make_unique<TestStrategy>('C');
    auto s2 = std::make_unique<TestStrategy>('C');
    auto s3 = std::make_unique<TestStrategy>('D');
    
    Simulator sim1(std::move(s1), std::move(s2), std::move(s3), "fast");
    sim1.playGame(1);
    auto scores1 = sim1.getScores();
    
    // Тест 2: DDD
    auto s4 = std::make_unique<TestStrategy>('D');
    auto s5 = std::make_unique<TestStrategy>('D');
    auto s6 = std::make_unique<TestStrategy>('D');
    
    Simulator sim2(std::move(s4), std::move(s5), std::move(s6), "fast");
    sim2.playGame(1);
    auto scores2 = sim2.getScores();
    
    // В CCD предатель получает больше (9), чем в DDD (1)
    EXPECT_GT(scores1[2], scores2[2]);
    
    // В CCD сотрудничающие получают больше (3), чем в DDD (1)
    EXPECT_GT(scores1[0], scores2[0]);
    EXPECT_GT(scores1[1], scores2[1]);
}

// 11. Тест - симулятор с большим количеством раундов
TEST(SimulatorTests, ManyRoundsPerformance) {
    auto s1 = std::make_unique<TestStrategy>('C');
    auto s2 = std::make_unique<TestStrategy>('D');
    auto s3 = std::make_unique<TestStrategy>('C');
    
    Simulator simulator(std::move(s1), std::move(s2), std::move(s3), "fast");
    simulator.playGame(100); 
    
    auto scores = simulator.getScores();
    // Проверяем, что очки ненулевые после многих раундов
    EXPECT_GT(scores[0] + scores[1] + scores[2], 0);
    
    // Все очки должны быть положительными
    EXPECT_GE(scores[0], 0);
    EXPECT_GE(scores[1], 0);
    EXPECT_GE(scores[2], 0);
}

// 12. Тест - разные начальные состояния
TEST(SimulatorTests, DifferentInitialStates) {
    // Разные комбинации стратегий
    std::vector<std::tuple<char, char, char, int, int, int>> testCases = {
        {'C', 'C', 'C', 7, 7, 7},    // CCC
        {'D', 'D', 'D', 1, 1, 1},    // DDD
        {'C', 'C', 'D', 3, 3, 9},    // CCD
        {'C', 'D', 'D', 0, 5, 5},    // CDD
    };
    
    for (const auto& [c1, c2, c3, exp1, exp2, exp3] : testCases) {
        auto s1 = std::make_unique<TestStrategy>(c1);
        auto s2 = std::make_unique<TestStrategy>(c2);
        auto s3 = std::make_unique<TestStrategy>(c3);
        
        Simulator simulator(std::move(s1), std::move(s2), std::move(s3), "fast");
        simulator.playGame(1);
        
        auto scores = simulator.getScores();
        EXPECT_EQ(scores[0], exp1) << "For combo " << c1 << c2 << c3;
        EXPECT_EQ(scores[1], exp2) << "For combo " << c1 << c2 << c3;
        EXPECT_EQ(scores[2], exp3) << "For combo " << c1 << c2 << c3;
    }
}



// 13. Тест - проверка порядка игроков
TEST(SimulatorTests, PlayerOrderConsistency) {
    // Создаем стратегии, которые всегда возвращают разные символы
    auto s1 = std::make_unique<TestStrategy>('C');
    auto s2 = std::make_unique<TestStrategy>('D');
    auto s3 = std::make_unique<TestStrategy>('C');
    
    Simulator simulator(std::move(s1), std::move(s2), std::move(s3), "fast");
    simulator.playGame(1);
    
    auto scores = simulator.getScores();
    // CDC => 3,9,3 (в зависимости от порядка)
    // Если порядок: s1=C, s2=D, s3=C => CDC => 3,9,3
    EXPECT_EQ(scores[0] + scores[1] + scores[2], 15);  // 3+9+3=15
}

// 15. Тест - интеграционный тест симулятора
TEST(SimulatorTests, IntegrationTest) {
    // Всегда сотрудничать
    auto s1 = std::make_unique<TestStrategy>('C');
    // Всегда предавать
    auto s2 = std::make_unique<TestStrategy>('D');
    // Всегда сотрудничать
    auto s3 = std::make_unique<TestStrategy>('C');
    
    Simulator simulator(std::move(s1), std::move(s2), std::move(s3), "fast");
    
    // Запускаем 10 раундов
    simulator.playGame(10);
    
    auto scores = simulator.getScores();
    
    // Проверяем логику:
    // Каждый раунд: CDC => 3,9,3
    // За 10 раундов: 30,90,30
    EXPECT_EQ(scores[0], 30);
    EXPECT_EQ(scores[1], 90);  // Предатель получает больше всего
    EXPECT_EQ(scores[2], 30);
    
    // Предатель должен иметь наибольший счет
    EXPECT_GT(scores[1], scores[0]);
    EXPECT_GT(scores[1], scores[2]);
    
    // Сотрудничающие должны иметь одинаковый счет
    EXPECT_EQ(scores[0], scores[2]);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}