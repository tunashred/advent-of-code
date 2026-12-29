#include <iostream>
#include <limits>
#include <sstream>
#include <regex>

#include "utils.hpp"

uint32_t digit_replace(uint32_t value, char from, char to) {
    std::string str_val = std::to_string(value);

    for (size_t i = 0; i < str_val.size(); i++) {
        if (str_val[i] == from) {
            str_val[i] = to;
        }
    }

    return static_cast<uint32_t>(std::stoi(str_val));
}

uint32_t dec_to_oct(uint32_t value) {
    uint32_t result = 0;
    uint32_t multiplier = 1;

    while (value > 0) {
        result += (value % 8) * multiplier;
        value /= 8;
        multiplier *= 10;
    }

    return result;
}

uint32_t press_button(uint32_t value, const std::string& button) {
    uint32_t temp = value;
    switch (button.size()) {
        // [A]
        case 1:
            temp = temp * 10 + static_cast<uint32_t>(button[0] - '0');
            break;
        
        case 2:
            // [*A]
            if (button[0] == '*') {
                temp *= static_cast<uint32_t>(button[1] - '0');
                break;
            }
            // [/A]
            temp /= static_cast<uint32_t>(button[1] - '0');
            break;

        case 3:
            // [oct]
            temp = dec_to_oct(temp);                
            break;

        case 4:
            if (button == "bksp") {
                temp /= 10;
                break;
            }
            // [A->B]
            temp = digit_replace(temp, button[0], button[button.size() - 1]);
            break;

        default:
            std::cerr << "why are you here?" << '\n';
            return std::numeric_limits<uint32_t>::lowest();
    }

    return temp >= 10'000 ? value : temp;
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

    std::vector<bool> reachable(10'000, false);
    std::queue<uint32_t> pending;

    reachable[0] = true;
    pending.push(0);
    while (!pending.empty()) {
        uint32_t value = pending.front();
        pending.pop();

        for (const auto& button : buttons) {
            uint32_t next_value = press_button(value, button);

            if (!reachable[next_value]) {
                reachable[next_value] = true;
                pending.push(next_value);
            }
        }
    }

    int sum = 0;

    for (uint32_t i = 1; i < reachable.size(); i++) {
        if (reachable[i]) {
            sum += i;
        }
    }

    std::cout << "sum: " << sum << '\n';

    return 0;
}
