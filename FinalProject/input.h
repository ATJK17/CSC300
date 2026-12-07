// Safe console input. Every function re-prompts until the answer is valid,
// so bad input (letters, blanks, out-of-range numbers) can never corrupt data
// or leave cin in a failed state.
#ifndef INPUT_H
#define INPUT_H

#include <climits>
#include <cstdlib>
#include <iostream>
#include <string>

// Read one full line. Exits cleanly if the input stream is closed.
inline std::string readLine(const std::string& prompt) {
    std::string line;
    std::cout << prompt;

    if (!std::getline(std::cin, line)) {
        std::cout << "\nInput closed. Exiting.\n";
        std::exit(0);
    }
    return line;
}

// Read a non-empty piece of text (leading/trailing spaces removed).
inline std::string readText(const std::string& prompt) {
    while (true) {
        std::string line = readLine(prompt);

        size_t first = line.find_first_not_of(" \t\r");
        if (first != std::string::npos) {
            size_t last = line.find_last_not_of(" \t\r");
            return line.substr(first, last - first + 1);
        }
        std::cout << "Input cannot be empty.\n";
    }
}

// Read a whole number between min and max (inclusive).
inline int readInt(const std::string& prompt, int min = INT_MIN, int max = INT_MAX) {
    while (true) {
        std::string line = readLine(prompt);

        try {
            size_t used = 0;
            int value = std::stoi(line, &used);

            if (used == line.size() && value >= min && value <= max) {
                return value;
            }
        } catch (...) {
            // not a number: fall through to the message below
        }

        if (min == INT_MIN && max == INT_MAX) {
            std::cout << "Please enter a valid number.\n";
        } else {
            std::cout << "Please enter a whole number from " << min
                      << " to " << max << ".\n";
        }
    }
}

// Read a yes/no answer.
inline bool readYesNo(const std::string& prompt) {
    while (true) {
        std::string answer = readLine(prompt);

        if (answer == "y" || answer == "Y" || answer == "yes" || answer == "Yes") return true;
        if (answer == "n" || answer == "N" || answer == "no" || answer == "No") return false;

        std::cout << "Please enter y or n.\n";
    }
}

#endif
