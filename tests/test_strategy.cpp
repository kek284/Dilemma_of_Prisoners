#include "../Strategy.h"
#include <gtest/gtest.h>
#include <vector>
#include <memory>
#include <random>

// Тестовые стратегии внутри тестового файла
class TestAllC : public Strategy {
public:
    std::string getName() const override { return "test_allc"; }
    char makeDecision(const std::vector<char>&, const std::vector<char>&, const std::vector<char>&) override {
        return 'C';
    }
    std::unique_ptr<Strategy> clone() const override {
        return std::make_unique<TestAllC>();
    }
};

class TestAllD : public Strategy {
public:
    std::string getName() const override { return "test_alld"; }
    char makeDecision(const std::vector<char>&, const std::vector<char>&, const std::vector<char>&) override {
        return 'D';
    }
    std::unique_ptr<Strategy> clone() const override {
        return std::make_unique<TestAllD>();
    }
};

class TestTFT : public Strategy {
public:
    std::string getName() const override { return "test_tft"; }
    char makeDecision(const std::vector<char>& myHistory,
                      const std::vector<char>& opp1History,
                      const std::vector<char>& opp2History) override {
        if (opp1History.empty() || opp2History.empty()) {
            return 'C';
        }
        if (opp1History.back() == 'D' || opp2History.back() == 'D') {
            return 'D';
        }
        return 'C';
    }
    std::unique_ptr<Strategy> clone() const override {
        return std::make_unique<TestTFT>();
    }
};

// 1. Тест стратегии allc - всегда сотрудничает
TEST(StrategyTests, AllC_AlwaysCooperates) {
    TestAllC strategy;
    std::vector<char> myHistory;
    std::vector<char> opp1History = {'C', 'D', 'D', 'D'};
    std::vector<char> opp2History = {'D', 'C', 'D', 'D'};
    
    // Всегда C, независимо от истории
    for (int i = 0; i < 5; i++) {
        EXPECT_EQ(strategy.makeDecision(myHistory, opp1History, opp2History), 'C');
        myHistory.push_back('C');
    }
    EXPECT_EQ(strategy.getName(), "test_allc");
}

// 2. Тест стратегии alld - всегда предает
TEST(StrategyTests, AllD_AlwaysDefects) {
    TestAllD strategy;
    std::vector<char> myHistory;
    std::vector<char> opp1History = {'C', 'C', 'C', 'C'};
    std::vector<char> opp2History = {'C', 'C', 'C', 'C'};
    
    // Всегда D, даже если все сотрудничают
    for (int i = 0; i < 5; i++) {
        EXPECT_EQ(strategy.makeDecision(myHistory, opp1History, opp2History), 'D');
        myHistory.push_back('D');
    }
    EXPECT_EQ(strategy.getName(), "test_alld");
}

// 3. Тест клонирования стратегий
TEST(StrategyTests, CloneWorks) {
    TestAllC original;
    auto clone = original.clone();
    
    EXPECT_NE(clone.get(), nullptr);
    EXPECT_EQ(original.getName(), clone->getName());
    
    std::vector<char> history;
    EXPECT_EQ(clone->makeDecision(history, history, history), 'C');
    
    // Клон должен быть независимым
    TestAllD original_d;
    auto clone_d = original_d.clone();
    EXPECT_EQ(clone_d->makeDecision(history, history, history), 'D');
}

// 4. Тест стратегии TFT - первый ход сотрудничает
TEST(StrategyTests, TFT_FirstMoveCooperates) {
    TestTFT strategy;
    std::vector<char> empty;
    
    EXPECT_EQ(strategy.makeDecision(empty, empty, empty), 'C');
    EXPECT_EQ(strategy.getName(), "test_tft");
}

// 5. Тест стратегии TFT - отвечает на предательство
TEST(StrategyTests, TFT_RespondsToDefection) {
    TestTFT strategy;
    
    std::vector<char> myHistory = {'C'};
    std::vector<char> opp1History = {'D'};  // оппонент предал
    std::vector<char> opp2History = {'C'};
    
    EXPECT_EQ(strategy.makeDecision(myHistory, opp1History, opp2History), 'D');
}

// 6. Тест стратегии TFT - продолжает сотрудничать при сотрудничестве
TEST(StrategyTests, TFT_ContinuesCooperating) {
    TestTFT strategy;
    
    std::vector<char> myHistory = {'C', 'C'};
    std::vector<char> opp1History = {'C', 'C'};  // оппоненты сотрудничают
    std::vector<char> opp2History = {'C', 'C'};
    
    EXPECT_EQ(strategy.makeDecision(myHistory, opp1History, opp2History), 'C');
}

// 7. Тест стратегии TFT - реагирует на любого предателя
TEST(StrategyTests, TFT_RespondsToAnyDefector) {
    TestTFT strategy;
    
    // Первый оппонент предал
    std::vector<char> myHistory = {'C'};
    std::vector<char> opp1History = {'D'};
    std::vector<char> opp2History = {'C'};
    EXPECT_EQ(strategy.makeDecision(myHistory, opp1History, opp2History), 'D');
    
    // Второй оппонент предал
    myHistory = {'C', 'D'};
    opp1History = {'C', 'C'};
    opp2History = {'C', 'D'};
    EXPECT_EQ(strategy.makeDecision(myHistory, opp1History, opp2History), 'D');
}

// 8. Тест виртуального деструктора 
TEST(StrategyTests, BaseClassFunctionality) {
    // Проверяем, что можно создавать указатели на базовый класс
    std::unique_ptr<Strategy> s1 = std::make_unique<TestAllC>();
    std::unique_ptr<Strategy> s2 = std::make_unique<TestAllD>();
    
    EXPECT_NE(s1, nullptr);
    EXPECT_NE(s2, nullptr);
    
    std::vector<char> empty;
    EXPECT_EQ(s1->makeDecision(empty, empty, empty), 'C');
    EXPECT_EQ(s2->makeDecision(empty, empty, empty), 'D');
}

// 9. Тест консистентности стратегий
TEST(StrategyTests, StrategyConsistency) {
    TestAllC strategy_c;
    TestAllD strategy_d;
    
    std::vector<char> history_c(10, 'C');
    std::vector<char> history_d(10, 'D');
    std::vector<char> mixed = {'C', 'D', 'C', 'D', 'C'};
    
    // AllC всегда C
    EXPECT_EQ(strategy_c.makeDecision(history_c, history_c, history_c), 'C');
    EXPECT_EQ(strategy_c.makeDecision(history_d, history_d, history_d), 'C');
    EXPECT_EQ(strategy_c.makeDecision(mixed, mixed, mixed), 'C');
    
    // AllD всегда D
    EXPECT_EQ(strategy_d.makeDecision(history_c, history_c, history_c), 'D');
    EXPECT_EQ(strategy_d.makeDecision(history_d, history_d, history_d), 'D');
    EXPECT_EQ(strategy_d.makeDecision(mixed, mixed, mixed), 'D');
}

// 10. Тест интерфейса Strategy
TEST(StrategyTests, InterfaceContracts) {
    // Проверяем, что все обязательные методы работают
    TestAllC strategy;
    
    // 1. getName() возвращает строку
    std::string name = strategy.getName();
    EXPECT_FALSE(name.empty());
    
    // 2. makeDecision() возвращает 'C' или 'D'
    std::vector<char> empty;
    char decision = strategy.makeDecision(empty, empty, empty);
    EXPECT_TRUE(decision == 'C' || decision == 'D');
    
    // 3. clone() создает новую копию
    auto clone = strategy.clone();
    EXPECT_NE(clone.get(), nullptr);
    EXPECT_EQ(strategy.getName(), clone->getName());
    
    // 4. Проверяем, что стратегия не крашится на пустых историях
    std::vector<char> long_history(100, 'C');
    char result = strategy.makeDecision(empty, long_history, empty);
    EXPECT_TRUE(result == 'C' || result == 'D');
}

// 11. Тест на пустые истории 
TEST(StrategyTests, EmptyHistoryHandling) {
    TestTFT strategy;
    std::vector<char> empty;
    
    // С пустыми историями
    EXPECT_EQ(strategy.makeDecision(empty, empty, empty), 'C');
    
    // С частичными историями
    std::vector<char> short_history = {'C'};
    EXPECT_EQ(strategy.makeDecision(short_history, short_history, empty), 'C');
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}