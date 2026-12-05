#include <iostream>
#include <sstream>

#include "utils.hpp"

int main() {
    std::stringstream stream{read_file("../../day_3/in.input")};
    std::string line;
    std::vector<std::vector<char>> forest;
    int ans = 0;

    while (std::getline(stream, line)) {
        forest.emplace_back(line.begin(), line.end());
    }

    print_matrix(forest);
    
    int forest_width = forest[0].size();
    char top_left, top_right, bottom_left, bottom_right;
    // square size choosing
    for (int square_width = 2; square_width <= forest_width; square_width++) {
        // choose a horizontal tree line to do sliding window
        for (int bottom_tree_line = square_width - 1; bottom_tree_line < forest.size(); bottom_tree_line++) {
            // do sliding window
            int top_tree_line = bottom_tree_line - square_width + 1;
            for (int left_column = 0; left_column <= forest_width - square_width; left_column++) {
                int right_column = left_column + square_width - 1;

                top_left     = forest[top_tree_line][left_column];
                top_right    = forest[top_tree_line][right_column];
                bottom_left  = forest[bottom_tree_line][left_column];
                bottom_right = forest[bottom_tree_line][right_column];
                
                if (top_left == '#' &&
                    top_right == '#' &&
                    bottom_left == '#' &&
                    bottom_right == '#') {
                    ans++;
                }
            }
        }
    }

    std::cout << "squares: " << ans << '\n';

    return 0;
}
