#include <cctype>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

void print_table(std::vector<std::string> fields, std::vector<std::size_t> counts) {
    std::string border(40, '=');

    std::cout << '\n' << border << '\n';
    std::cout << std::left << std::setw(25) << "Text Metric" << ' ' << std::setw(10)
              << "Count" << '\n';
    std::cout << border << '\n';

    for (std::size_t i{0}; i < fields.size() && i < counts.size(); ++i) {
        std::cout << std::setw(25) << fields[i] << ' ' << std::setw(10) << counts[i]
                  << '\n';
    }

    std::cout << border << '\n';
}

std::vector<std::size_t> analyze_text(std::vector<std::string> text) {
    std::vector<std::size_t> stats(8);

    stats[0] = text.size(); // lines
    stats[2] += (text.size() - 1);
    stats[6] += (text.size() - 1);

    for (std::string line : text) {
        stats[2] += line.size(); // characters
        bool any_chr{false};

        for (std::size_t i = 0; i < line.size(); i++) {
            unsigned char ch{static_cast<unsigned char>(line[i])};

            bool vowel = std::tolower(ch) == 'a' || std::tolower(ch) == 'e'
                         || std::tolower(ch) == 'i' || std::tolower(ch) == 'o'
                         || std::tolower(ch) == 'u';

            if (vowel) {
                stats[3] += 1;
                any_chr = true;
            } else if (std::isalpha(ch)) {
                stats[4] += 1;
                any_chr = true;
            } else if (std::isdigit(ch)) {
                stats[5] += 1;
                any_chr = true;
            } else if (std::isspace(ch)) {
                stats[6] += 1;

                if (any_chr) {
                    stats[1] += 1;
                    any_chr = false;
                }
            } else {
                stats[7] += 1;
                any_chr = true;
            }

            if ((i == line.size() - 1) && any_chr) {
                stats[1] += 1;
            }
        }
    }

    return stats;
};

std::vector<std::string> input_lines() {
    std::vector<std::string> lines;

    while (true) {
        std::string line{};

        // since this will be the first instance cin >> occurs
        std::getline(std::cin, line);

        if (line.empty()) {
            break;
        }
        lines.push_back(line);
    }

    return lines;
}

int main() {
    std::cout << "--- Program 18: Text & String Analysis ---" << '\n';
    std::cout << "Enter your text below (Press Enter on an empty line to finish):\n";

    std::vector<std::string> lines = input_lines();

    if (lines.empty()) {
        std::cout << "\nNo text entered." << '\n';
        return 0;
    }

    std::vector<std::string> fields{"Lines",       "Words",
                                    "Characters",  "Vowels",
                                    "Consonants",  "Digits",
                                    "Whitespaces", "Special Characters"};
    std::vector<std::size_t> stats = analyze_text(lines);
    print_table(fields, stats);

    return 0;
}