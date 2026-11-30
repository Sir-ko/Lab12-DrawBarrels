#include <string>
#include <iostream>
#include <exception>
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
                if(num >= min && num <= max)
                    return num;
            }
            catch (std::exception& msg){
                std::cout << std::endl << "Incorrect number, try again (Error: " << msg.what() << ")" << std::endl;
            }
        } while (true);
    }
};