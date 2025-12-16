#include "game_matrix.h"
#include <gtest/gtest.h>
#include <vector>

// 1. Тест матрицы - все сотрудничают
TEST(GameMatrixTests, AllCooperateMatrix) {
    GameMatrix matrix;
    auto scores = matrix.getScores('C', 'C', 'C');
    
    EXPECT_EQ(scores.size(), 3);
    EXPECT_EQ(scores[0], 7);
    EXPECT_EQ(scores[1], 7);
    EXPECT_EQ(scores[2], 7);
}

// 2. Тест матрицы - все предают
TEST(GameMatrixTests, AllDefectMatrix) {
    GameMatrix matrix;
    auto scores = matrix.getScores('D', 'D', 'D');
    
    EXPECT_EQ(scores.size(), 3);
    EXPECT_EQ(scores[0], 1);
    EXPECT_EQ(scores[1], 1);
    EXPECT_EQ(scores[2], 1);
}

// 3. Тест матрицы - один предает (CCD)
TEST(GameMatrixTests, OneDefectsCCD) {
    GameMatrix matrix;
    auto scores = matrix.getScores('C', 'C', 'D');
    
    EXPECT_EQ(scores[0], 3);  // Первый (C)
    EXPECT_EQ(scores[1], 3);  // Второй (C) 
    EXPECT_EQ(scores[2], 9);  // Третий (D) - получает больше
}

// 4. Тест матрицы - один предает (CDC)
TEST(GameMatrixTests, OneDefectsCDC) {
    GameMatrix matrix;
    auto scores = matrix.getScores('C', 'D', 'C');
    
    EXPECT_EQ(scores[0], 3);  // Первый (C)
    EXPECT_EQ(scores[1], 9);  // Второй (D) - получает больше
    EXPECT_EQ(scores[2], 3);  // Третий (C)
}

// 5. Тест матрицы - один предает (DCC)
TEST(GameMatrixTests, OneDefectsDCC) {
    GameMatrix matrix;
    auto scores = matrix.getScores('D', 'C', 'C');
    
    EXPECT_EQ(scores[0], 9);  // Первый (D) - получает больше
    EXPECT_EQ(scores[1], 3);  // Второй (C)
    EXPECT_EQ(scores[2], 3);  // Третий (C)
}

// 6. Тест матрицы - два предают (CDD)
TEST(GameMatrixTests, TwoDefectCDD) {
    GameMatrix matrix;
    auto scores = matrix.getScores('C', 'D', 'D');
    
    EXPECT_EQ(scores[0], 0);  // Первый (C) - получает 0
    EXPECT_EQ(scores[1], 5);  // Второй (D)
    EXPECT_EQ(scores[2], 5);  // Третий (D)
}

// 7. Тест матрицы - два предают (DCD)
TEST(GameMatrixTests, TwoDefectDCD) {
    GameMatrix matrix;
    auto scores = matrix.getScores('D', 'C', 'D');
    
    EXPECT_EQ(scores[0], 5);  // Первый (D)
    EXPECT_EQ(scores[1], 0);  // Второй (C) - получает 0
    EXPECT_EQ(scores[2], 5);  // Третий (D)
}



// 8. Тест матрицы - симметричность (CCC и DDD дают равные очки всем)
TEST(GameMatrixTests, SymmetricCases) {
    GameMatrix matrix;
    
    auto scores_ccc = matrix.getScores('C', 'C', 'C');
    EXPECT_EQ(scores_ccc[0], scores_ccc[1]);
    EXPECT_EQ(scores_ccc[1], scores_ccc[2]);
    
    auto scores_ddd = matrix.getScores('D', 'D', 'D');
    EXPECT_EQ(scores_ddd[0], scores_ddd[1]);
    EXPECT_EQ(scores_ddd[1], scores_ddd[2]);
}

// 9. Тест матрицы - несуществующая комбинация
TEST(GameMatrixTests, InvalidCombination) {
    GameMatrix matrix;
    
    auto scores = matrix.getScores('X', 'Y', 'Z');
    EXPECT_EQ(scores.size(), 3);
    EXPECT_EQ(scores[0], 0);
    EXPECT_EQ(scores[1], 0);
    EXPECT_EQ(scores[2], 0);
}

// 10. Тест матрицы - граничные случаи (строчные буквы)
TEST(GameMatrixTests, LowercaseLetters) {
    GameMatrix matrix;
    
    // неверные комбинации
    auto scores = matrix.getScores('c', 'd', 'c');
    EXPECT_EQ(scores[0], 0);
    EXPECT_EQ(scores[1], 0);
    EXPECT_EQ(scores[2], 0);
}

// 11. Тест матрицы - проверка всех 8 возможных комбинаций
TEST(GameMatrixTests, AllPossibleCombinations) {
    GameMatrix matrix;
    
  
    std::vector<std::string> combos = {"CCC", "CCD", "CDC", "DCC", 
                                       "CDD", "DCD", "DDC", "DDD"};
    
    for (const auto& combo : combos) {
        auto scores = matrix.getScores(combo[0], combo[1], combo[2]);
        EXPECT_EQ(scores.size(), 3);
        EXPECT_GE(scores[0], 0); 
        EXPECT_GE(scores[1], 0);
        EXPECT_GE(scores[2], 0);
    }
}

// 12. Тест матрицы - сумма очков в разных ситуациях
TEST(GameMatrixTests, ScoreTotals) {
    GameMatrix matrix;
    
    // CCC: 7+7+7 = 21
    auto scores1 = matrix.getScores('C', 'C', 'C');
    int total1 = scores1[0] + scores1[1] + scores1[2];
    EXPECT_EQ(total1, 21);
    
    // DDD: 1+1+1 = 3
    auto scores2 = matrix.getScores('D', 'D', 'D');
    int total2 = scores2[0] + scores2[1] + scores2[2];
    EXPECT_EQ(total2, 3);
    
    // CCD: 3+3+9 = 15
    auto scores3 = matrix.getScores('C', 'C', 'D');
    int total3 = scores3[0] + scores3[1] + scores3[2];
    EXPECT_EQ(total3, 15);
}

// 13. Тест матрицы - проверка правильности распределения очков
TEST(GameMatrixTests, ScoreDistribution) {
    GameMatrix matrix;
    
    // В CCD: два сотрудничающих получают одинаково, предатель - больше
    auto scores = matrix.getScores('C', 'C', 'D');
    EXPECT_EQ(scores[0], scores[1]);  // Два C получают одинаково
    EXPECT_GT(scores[2], scores[0]);  // D получает больше чем C
    
    // В CDD: сотрудничающий получает 0, предатели получают одинаково
    scores = matrix.getScores('C', 'D', 'D');
    EXPECT_EQ(scores[0], 0);          // C получает 0
    EXPECT_EQ(scores[1], scores[2]);  // Два D получают одинаково
    EXPECT_GT(scores[1], 0);          // D получает положительные очки
}

