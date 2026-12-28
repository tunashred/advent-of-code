#include <iostream>
#include <limits>
#include <numeric>
#include <sstream>
#include <regex>
#include <unordered_set>

#include "utils.hpp"

int digit_replace(int value, char from, char to) {
    std::string str_val = std::to_string(value);

    for (size_t i = 0; i < str_val.size(); i++) {
        if (str_val[i] == from) {
            str_val[i] = to;
        }
    }
    return std::stoi(str_val);
}

int dec_to_oct(int value) {
    int result = 0;
    int multiplier = 1;

    while (value > 0) {
        result += (value % 8) * multiplier;
        value /= 8;
        multiplier *= 10;
    }
    return result;
}

int command(const std::vector<std::string>& buttons) {
    int value = 0;
    for (const auto& button : buttons) {
        switch (button.size()) {
            // [A]
            case 1:
                value = value * 10 + button[0] - '0';
                break;
            
            case 2:
                // [*A]
                if (button[0] == '*') {
                    value *= button[1] - '0';
                    break;
                }
                // [/A]
                value /= button[1] - '0';
                break;

            case 3:
                // [oct]
                value = dec_to_oct(value);                
                break;

            case 4:
                if (button == "bksp") {
                    value /= 10;
                    break;
                }
                // [A->B]
                value = digit_replace(value, button[0], button[button.size() - 1]);
                break;

            default:
                std::cerr << "why are you here?" << '\n';
                return std::numeric_limits<int>::lowest();
        }
    }
    return value;
}

void generate_combinations(size_t target_len, const std::vector<std::string>& buttons,
                           std::vector<std::string>& combination, std::vector<std::vector<std::string>>& combinations) {
    if (combination.size() == target_len) {
        combinations.push_back(combination);
        return;
    }

    for (const auto& button : buttons) {
        combination.push_back(button);

        generate_combinations(target_len, buttons, combination, combinations);

        combination.pop_back();
    }
}

int main() {
    std::stringstream stream{read_file("../../day_5/in.input")};
    std::string line;
    std::vector<std::string> buttons;

    std::getline(stream, line);

    const std::regex expr(R"(\[([1-9]|\*[1-9]|/[1-9]|[0-9]->[0-9]|oct|bksp)\])");

    auto it = std::sregex_iterator(line.begin(), line.end(), expr);
    auto end = std::sregex_iterator();

    while (it != end) {
        auto match = *it;
        buttons.push_back(match[1].str());
        it++;
    }

    std::unordered_set<int> encountered;    
    int sum = 0;

    std::vector<std::vector<std::string>> combinations;
    std::vector<std::string> combo;
    for (size_t i = 1; i <= 3; i++) {
        generate_combinations(i, buttons, combo, combinations);
    }

    for (const auto& combination : combinations) {
        print_vector(combination);
        encountered.insert(command(combination));
    }

    sum = std::accumulate(encountered.begin(), encountered.end(), 0);

    std::cout << "sum: " << sum << '\n';

    return 0;
}
