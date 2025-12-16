//command_line.h
#ifndef COMMAND_LINE_H
#define COMMAND_LINE_H

#include <string>
#include <vector>
#include <map>
#include<iostream>

class CommandLine {
    public:
        std::vector<std::string> strategies;
        std::string mode = "detailed";
        int steps = 10;
        std::string configs_dir = "configs";
        std::string matrix_file = "";

        void parse(int argc, char* argv[]) {
            strategies.clear();

            for (int i = 1; i < argc; i++) {
                std::string arg = argv[i];
                if (arg.find("--mode=") == 0) {
                    mode = arg.substr(7);
                } else if (arg.find("--steps=") == 0) {
                    steps = std::stoi(arg.substr(8));
                } else if (arg.find("--configs=") == 0) {
                    configs_dir = arg.substr(10); //путь к директории с конфигами
                } else if (arg.find("--matrix=") == 0) {
                    matrix_file = arg.substr(9); //имя файла 
                } else {
                    // Это имя стратегии
                    strategies.push_back(arg);
                }
            }
        if (strategies.size() > 3 && mode == "detailed") {
            mode = "tournament";
        }
    }
    void printUsage() {
        std::cout << "Опции:\n";
        std::cout << "  --mode=detailed|fast|tournament\n";
        std::cout << "  --steps=N\n"; 
        std::cout << "  --configs=dirname\n";
        std::cout << "  --matrix=filename\n";
    }
};

#endif
