#include <iostream>
#include <set>
#include <sstream>

#include "utils.hpp"

using Point = std::pair<int, int>;
using Square = std::array<Point, 4>;

int main() {
    std::stringstream stream{read_file("../../day_3/in.input")};

    std::string line;
    std::vector<std::vector<char>> forest;

    while (std::getline(stream, line)) {
        forest.emplace_back(line.begin(), line.end());
    }

    std::vector<Point> points;

    // collect all '#' coordinates
    for (int row = 0; row < static_cast<int>(forest.size()); row++) {
        for (int column = 0; column < static_cast<int>(forest[row].size()); column++) {
            if (forest[row][column] == '#') {
                points.emplace_back(row, column);
            }
        }
    }

    std::set<Square> squares;

    // consider every pair of points as opposite corners
    for (std::size_t i = 0; i < points.size(); i++) {
        for (std::size_t j = i + 1; j < points.size(); j++) {
            auto [row1, column1] = points[i];
            auto [row2, column2] = points[j];

            int dr = row2 - row1;
            int dc = column2 - column1;

            // calculate the other two corners
            int br = row1 + row2 - dc;
            int bc = column1 + column2 + dr;

            int drow = row1 + row2 + dc;
            int dcol = column1 + column2 - dr;

            // the other corners must have integer coordinates
            if (br % 2 != 0 || bc % 2 != 0 ||
                drow % 2 != 0 || dcol % 2 != 0) {
                continue;
            }

            // obtained by rotating 90 degrees A with C since they are opposite corners
            Point B = {br / 2, bc / 2};
            Point D = {drow / 2, dcol / 2};

            auto is_valid = [&](Point p) {
                auto [row, column] = p;

                return row >= 0 &&
                       row < static_cast<int>(forest.size()) &&
                       column >= 0 &&
                       column < static_cast<int>(forest[row].size()) &&
                       forest[row][column] == '#';
            };

            if (!is_valid(B) || !is_valid(D)) {
                continue;
            }

            // sort corners to obtain a canonical representation
            Square square = {points[i], points[j], B, D};
            std::sort(square.begin(), square.end());

            squares.insert(square);
        }
    }

    std::cout << "Squares found: " << squares.size() << '\n';

    return 0;
}
