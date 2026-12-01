#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

namespace {

void displayMenu() {
    std::cout << "\n=============================\n";
    std::cout << "      Basic Calculator\n";
    std::cout << "=============================\n";
    std::cout << "1. Addition (+)\n";
    std::cout << "2. Subtraction (-)\n";
    std::cout << "3. Multiplication (*)\n";
    std::cout << "4. Division (/)\n";
    std::cout << "5. Exit\n";
    std::cout << "-----------------------------\n";
}

template <typename T>
bool readInput(const std::string& prompt, const std::string& errorMessage, T& value) {
    std::string line;
    while (true) {
        std::cout << prompt;
        if (!std::getline(std::cin, line)) {
            return false;
        }

        std::istringstream iss(line);
        T parsed{};
        char trailing{};
        if ((iss >> parsed) && !(iss >> trailing) &&
            std::isfinite(static_cast<double>(parsed))) {
            value = parsed;
            return true;
        }

        std::cout << errorMessage << '\n';
    }
}

bool performOperation(int choice, double a, double b, double& result, char& opSymbol) {
    switch (choice) {
        case 1:
            opSymbol = '+';
            result = a + b;
            return true;
        case 2:
            opSymbol = '-';
            result = a - b;
            return true;
        case 3:
            opSymbol = '*';
            result = a * b;
            return true;
        case 4:
            opSymbol = '/';
            if (b == 0.0) {
                std::cout << "Error: Division by zero is not allowed.\n";
                return false;
            }
            result = a / b;
            return true;
        default:
            return false;
    }
}

}  // namespace

int main() {
    while (true) {
        displayMenu();

        int choice = 0;
        if (!readInput("Select an operation (1-5): ",
                       "Invalid input. Please enter a whole number from 1 to 5.",
                       choice)) {
            std::cout << "\nInput stream ended. Exiting calculator.\n";
            break;
        }

        if (choice == 5) {
            std::cout << "Exiting calculator. Goodbye!\n";
            break;
        }

        if (choice < 1 || choice > 5) {
            std::cout << "Invalid choice. Please select an option from 1 to 5.\n";
            continue;
        }

        double first = 0.0;
        double second = 0.0;
        if (!readInput("Enter the first number: ",
                       "Invalid input. Please enter a valid number.",
                       first) ||
            !readInput("Enter the second number: ",
                       "Invalid input. Please enter a valid number.",
                       second)) {
            std::cout << "\nInput stream ended. Exiting calculator.\n";
            break;
        }

        double result = 0.0;
        char opSymbol = '?';
        if (performOperation(choice, first, second, result, opSymbol)) {
            std::cout << std::setprecision(10)
                      << "Result: " << first << ' ' << opSymbol << ' ' << second
                      << " = " << result << '\n';
        }
    }

    return 0;
}
