cmake_minimum_required(VERSION 3.10)

# Включаем директории
include_directories(${CMAKE_SOURCE_DIR})

# Тесты стратегий
add_executable(test_strategy 
    test_strategy.cpp
    ${CMAKE_SOURCE_DIR}/Strategy.cpp
)
target_link_libraries(test_strategy GTest::gtest GTest::gtest_main pthread)

# Тесты матрицы
add_executable(test_matrix 
    test_matrix.cpp
    ${CMAKE_SOURCE_DIR}/Strategy.cpp
    ${CMAKE_SOURCE_DIR}/GameMatrix.cpp
)
target_link_libraries(test_matrix GTest::gtest GTest::gtest_main pthread)

# Тесты фабрики
add_executable(test_factory 
    test_factory.cpp
    ${CMAKE_SOURCE_DIR}/Strategy.cpp
    ${CMAKE_SOURCE_DIR}/GameMatrix.cpp
)
target_link_libraries(test_factory GTest::gtest GTest::gtest_main pthread)

# Тесты симулятора
add_executable(test_simulator 
    test_simulator.cpp
    ${CMAKE_SOURCE_DIR}/Strategy.cpp
    ${CMAKE_SOURCE_DIR}/GameMatrix.cpp
)
target_link_libraries(test_simulator GTest::gtest GTest::gtest_main pthread)

# Добавляем тесты в CTest
add_test(NAME StrategyTests COMMAND test_strategy)
add_test(NAME MatrixTests COMMAND test_matrix)
add_test(NAME FactoryTests COMMAND test_factory)
add_test(NAME SimulatorTests COMMAND test_simulator)