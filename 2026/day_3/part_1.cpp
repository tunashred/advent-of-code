#include <iostream>
#include <sstream>

#include "utils.hpp"

// extending till max trying to find as many squares that have the top left corner at the given coordinates
int count_top_left_normal_squares(const std::vector<std::vector<char>>& forest, int line, int column) {
    char top_left = forest[line][column];
    char top_right, bottom_left, bottom_right;
    int count = 0;

    for (int square_width = 2; square_width + line <= forest.size() && square_width + column <= forest[0].size(); square_width++) {
        top_right    = forest[line][column + square_width - 1];
        bottom_left  = forest[line + square_width - 1][column];
        bottom_right = forest[line + square_width - 1][column + square_width - 1];

        if (top_left == '#' &&
            top_right == '#' &&
            bottom_left == '#' &&
            bottom_right == '#') {
            count++;
        }
    }
    return count;
}

int main() {
    std::stringstream stream{read_file("../../day_3/in.input")};
    std::string line;
    std::vector<std::vector<char>> forest;
    int ans = 0;

    while (std::getline(stream, line)) {
        forest.emplace_back(line.begin(), line.end());
    }

    print_pretty_matrix(forest);
    
    int forest_width = forest[0].size();
    char top_left, top_right, bottom_left, bottom_right;

    for (int i = 0; i < forest.size(); i++) {
        for (int j = 0; j < forest_width; j++) {
            if (forest[i][j] != '#') {
                continue;
            }
            ans += count_top_left_normal_squares(forest, i, j);
        }
    }

    std::cout << "squares: " << ans << '\n';

    return 0;
}
