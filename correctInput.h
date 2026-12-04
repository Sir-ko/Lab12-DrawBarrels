#pragma once
#include <string>
#include <iostream>
#include <exception>
#include "logger.h"
class CorrectInput {
public:
    static int inputInt(int min, int max) {
        int num;
        std::string input;
        std::cout << "Input correct number: ";
        do {
            getline(std::cin, input);
            try {
                num = std::stoi(input);
                if(num >= min && num <= max) {
                    Logger::log(LogLevel::Info, "User input: " + std::to_string(num));
                    return num;
                } else {
                Logger::log(LogLevel::Warning, "User input out of range: " + input);
                std::cout << "Out of range [" << min << ".." << max << "], try again: ";
                continue;
}
            }
            catch (std::exception& msg){
                Logger::log(LogLevel::Error, "User input error: " + input);
                std::cout << "\nIncorrect number, try again (Error: " << msg.what() << ")\n";
            }
        } while (true);
    }
};