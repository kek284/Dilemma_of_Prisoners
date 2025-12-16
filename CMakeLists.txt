cmake_minimum_required(VERSION 3.10)
project(prisoners_dilemma)

set(CMAKE_CXX_STANDARD 14)

# Основная программа
add_executable(prisoners_dilemma
    main_fixed.cpp  # У тебя main_fixed.cpp, а не main.cpp!
    Strategy.cpp
    GameMatrix.cpp
)

# Тесты
enable_testing()

# Находим GoogleTest
find_package(GTest)

if(GTest_FOUND)
    message(STATUS "Google Test found, building tests")
    
    # Подключаем директорию с тестами
    add_subdirectory(tests)
    
else()
    message(WARNING "Google Test not found, skipping tests")
endif()