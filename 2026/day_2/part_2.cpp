#include <iostream>
#include <sstream>

#include "utils.hpp"

int main() {
    std::stringstream stream{read_file("../../day_2/in.input")};
    int distance = 0;

    static std::unordered_map<char, int> colours = {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5}
    };

    const std::string input(stream.str());
    std::unordered_map<char, int> colour_occurences;
    for (char c : input) {
        colour_occurences[c]++;
    }

    std::string ordered("rvbgyo");
    std::string sorted_input("");
    for (char c : ordered) {
        std::string temp(colour_occurences[c], c);
        sorted_input += temp;
    }

    int current = 0;
    for (const char colour : sorted_input) {
        int next = colours.at(colour);

        int step = (next - current + 6) % 6;
        distance += step == 0 ? 6 : step;

        current = next;
    }

    std::cout << "distance: " << distance << '\n';

    return 0;
}
