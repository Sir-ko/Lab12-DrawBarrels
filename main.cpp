#include <iostream>
#include "correctInput.h"
#include "logger.h"
#include <vector>
#include <random>
#include <algorithm>

int main() {
    std::random_device rd; // creating a random numbers generator
    std::mt19937 rng(rd());

    Logger::log(LogLevel::Info, "program started");

    std::cout << "A program to draw barrels from 1 to N. Input N:" << std::endl;
    int N = CorrectInput::inputInt(2, 100);
    Logger::log(LogLevel::Info, "N = " + std::to_string(N));

    std::vector<int> numbers(N, 0); // creating a vector 1..N
    for(int i = 0; i < N; i++) {
        numbers[i] = i+1;
    }

    std::vector<int> drawedBarrels;

    std::cout << "Press ENTER to draw a barrel, or 'q' to quit." << std::endl;
    std::string input;
    int i = 0;

    while (!numbers.empty()) {
    std::getline(std::cin, input);
    if (input == "q" || input == "Q") {
        Logger::log(LogLevel::Info, "Game interrupted by user");
        break;
    }

    std::uniform_int_distribution<int> dist(0, static_cast<int>(numbers.size()) - 1);
    int idx = dist(rng);
    int value = numbers[idx];

    Logger::log(LogLevel::Info,
        "draw #" + std::to_string(i + 1) +
        ": idx=" + std::to_string(idx) +
        ", value=" + std::to_string(value) +
        ", remaining=" + std::to_string(numbers.size()));

    drawedBarrels.push_back(value);
    numbers.erase(numbers.begin() + idx);
    ++i;
    std::cout << "Drawn: " << value << " (left: " << numbers.size() << ")" << std::endl;
    }
    std::cout << "Drawed barrels: ";
    for(auto it = drawedBarrels.begin(); it != drawedBarrels.end(); ++it) {
        std::cout << *it << " ";
    }

    Logger::log(LogLevel::Info, "program finished");
    return 0;
}