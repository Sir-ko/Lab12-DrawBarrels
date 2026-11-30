#include <iostream>
#include "correctInput.h"
#include "logger.h"          // ← добавлено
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

    std::cout << "Input k (amount of barrels to draw, 1 <= k <= " << N << ")" << std::endl;
    int k = CorrectInput::inputInt(1, N);
    Logger::log(LogLevel::Info, "k = " + std::to_string(k));

    if (k == N) {
        Logger::log(LogLevel::Warning, "k == N: all barrels will be drawn");
    }

    std::vector<int> drawedBarrels;
    drawedBarrels.reserve(k);

    for (int i = 0; i < k; ++i) {
        std::uniform_int_distribution<int> dist(0, static_cast<int>(numbers.size()) - 1);
        int idx = dist(rng); // generating random index to draw
        int value = numbers[idx];

        Logger::log(LogLevel::Info,
            "draw #" + std::to_string(i + 1) +
            ": idx=" + std::to_string(idx) +
            ", value=" + std::to_string(value) +
            ", remaining=" + std::to_string(numbers.size()));

        drawedBarrels.push_back(value);
        numbers.erase(numbers.begin() + idx); // deleting drawed number
    }

    std::cout << "Drawed barrels: ";
    for(auto it = drawedBarrels.begin(); it != drawedBarrels.end(); ++it) {
        std::cout << *it << " ";
    }

    Logger::log(LogLevel::Info, "program finished");
    return 0;
}