#include "Strategy_factory.h"
#include "Strategy_registration.h"
#include "game_matrix.h"
#include "Simulator.h"
#include <gtest/gtest.h>
#include <memory>
#include <vector>

// 1. Тест фабрики - создание стратегий
TEST(FactoryTests, FactoryCreatesAllStrategies) {
    Strategyfactory factory;
    registerAllStrategies(factory);
    
    EXPECT_NE(factory.create("allc"), nullptr);
    EXPECT_NE(factory.create("alld"), nullptr);
    EXPECT_NE(factory.create("tft"), nullptr);
    EXPECT_NE(factory.create("tft2"), nullptr);
    EXPECT_NE(factory.create("random"), nullptr);
    EXPECT_NE(factory.create("haha"), nullptr);
    
    EXPECT_EQ(factory.create("nonexistent"), nullptr);
}

// 2. Тест фабрики - уникальные объекты
TEST(FactoryTests, FactoryCreatesUniqueObjects) {
    Strategyfactory factory;
    registerAllStrategies(factory);
    
    auto s1 = factory.create("allc");
    auto s2 = factory.create("allc");
    
    EXPECT_NE(s1.get(), nullptr);
    EXPECT_NE(s2.get(), nullptr);
    EXPECT_NE(s1.get(), s2.get()); 
    EXPECT_EQ(s1->getName(), "allc");
    EXPECT_EQ(s2->getName(), "allc");
}

// 3. Тест матрицы - все сотрудничают
TEST(MatrixTests, AllCooperateMatrix) {
    GameMatrix matrix;
    auto scores = matrix.getScores('C', 'C', 'C');
    
    EXPECT_EQ(scores.size(), 3);
    EXPECT_EQ(scores[0], 7);
    EXPECT_EQ(scores[1], 7);
    EXPECT_EQ(scores[2], 7);
}

// 4. Тест матрицы - все предают
TEST(MatrixTests, AllDefectMatrix) {
    GameMatrix matrix;
    auto scores = matrix.getScores('D', 'D', 'D');
    
    EXPECT_EQ(scores.size(), 3);
    EXPECT_EQ(scores[0], 1);
    EXPECT_EQ(scores[1], 1);
    EXPECT_EQ(scores[2], 1);
}

// 5. Тест матрицы - один предает
TEST(MatrixTests, OneDefectsMatrix) {
    GameMatrix matrix;
    auto scores = matrix.getScores('C', 'C', 'D');
    
    EXPECT_EQ(scores[0], 3);  // Первый (C)
    EXPECT_EQ(scores[1], 3);  // Второй (C)
    EXPECT_EQ(scores[2], 9);  // Третий (D) - получает больше
}

// 6. Тест матрицы - два предают
TEST(MatrixTests, TwoDefectMatrix) {
    GameMatrix matrix;
    auto scores = matrix.getScores('C', 'D', 'D');
    
    EXPECT_EQ(scores[0], 0);  // Первый (C)
    EXPECT_EQ(scores[1], 5);  // Второй (D)
    EXPECT_EQ(scores[2], 5);  // Третий (D)
}

// 7. Тест матрицы - несуществующая комбинация
TEST(MatrixTests, InvalidCombinationMatrix) {
    GameMatrix matrix;
    auto scores = matrix.getScores('X', 'Y', 'Z');
    
    EXPECT_EQ(scores.size(), 3);
    EXPECT_EQ(scores[0], 0);
    EXPECT_EQ(scores[1], 0);
    EXPECT_EQ(scores[2], 0);
}

// 8. Тест стратегии allc - всегда сотрудничает
TEST(StrategyTests, AllC_AlwaysCooperates) {
    Strategyfactory factory;
    registerAllStrategies(factory);
    
    auto strategy = factory.create("allc");
    ASSERT_NE(strategy, nullptr);
    
    std::vector<char> history;
    std::vector<char> opp1 = {'D', 'D', 'D'};
    std::vector<char> opp2 = {'D', 'D', 'D'};
    
    // Даже если все предают, allc все равно сотрудничает
    for (int i = 0; i < 5; i++) {
        EXPECT_EQ(strategy->makeDecision(history, opp1, opp2), 'C');
        history.push_back('C');
    }
}

// 9. Тест стратегии alld - всегда предает
TEST(StrategyTests, AllD_AlwaysDefects) {
    Strategyfactory factory;
    registerAllStrategies(factory);
    
    auto strategy = factory.create("alld");
    ASSERT_NE(strategy, nullptr);
    
    std::vector<char> history;
    std::vector<char> opp1 = {'C', 'C', 'C'};
    std::vector<char> opp2 = {'C', 'C', 'C'};
    
    // Даже если все сотрудничают, alld все равно предает
    for (int i = 0; i < 5; i++) {
        EXPECT_EQ(strategy->makeDecision(history, opp1, opp2), 'D');
        history.push_back('D');
    }
}

// 10. Тест стратегии tft - первый ход сотрудничает
TEST(StrategyTests, TFT_FirstMoveCooperates) {
    Strategyfactory factory;
    registerAllStrategies(factory);
    
    auto strategy = factory.create("tft");
    ASSERT_NE(strategy, nullptr);
    
    std::vector<char> empty;
    EXPECT_EQ(strategy->makeDecision(empty, empty, empty), 'C');
}


// 11. Тест стратегии tft - продолжает сотрудничать
TEST(StrategyTests, TFT_ContinuesCooperating) {
    Strategyfactory factory;
    registerAllStrategies(factory);
    
    auto strategy = factory.create("tft");
    ASSERT_NE(strategy, nullptr);
    
    std::vector<char> myHistory = {'C', 'C'};
    std::vector<char> opp1History = {'C', 'C'};  // оппонент сотрудничает
    std::vector<char> opp2History = {'C', 'C'};
    
    EXPECT_EQ(strategy->makeDecision(myHistory, opp1History, opp2History), 'C');
}

// 12. Тест симулятора - начальные очки ноль
TEST(SimulatorTests, SimulatorInitialScoresZero) {
    Strategyfactory factory;
    registerAllStrategies(factory);
    
    auto s1 = factory.create("allc");
    auto s2 = factory.create("allc");
    auto s3 = factory.create("allc");
    
    Simulator simulator(std::move(s1), std::move(s2), std::move(s3), "fast");
    
    auto scores = simulator.getScores();
    EXPECT_EQ(scores.size(), 3);
    EXPECT_EQ(scores[0], 0);
    EXPECT_EQ(scores[1], 0);
    EXPECT_EQ(scores[2], 0);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}