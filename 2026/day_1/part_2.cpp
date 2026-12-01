#include <iostream>
#include <sstream>

#include "utils.hpp"

int main() {
    std::stringstream stream{read_file("../../day_1/in.input")};
    std::string line;
    std::unordered_map<int, int> map;
    std::array<int, 3> ans{};

    while (std::getline(stream, line)) {
        int id = std::stoi(line);
        if (map.find(id) != map.end()) {
            map[id] = map[id] + 1;
        } else {
            map[id] = 1;
        }
    }

    auto my_min = [](const std::pair<int, int>& p1, const std::pair<int, int>& p2) {
        return p1.second < p2.second;
    };

    // not my proudest brute-force but i am lazy
    auto it = std::min_element(map.begin(), map.end(), my_min);
    ans[0] = it->first;
    map.erase(it);

    it = std::min_element(map.begin(), map.end(), my_min);
    ans[1] = it->first;
    map.erase(it);

    it = std::min_element(map.begin(), map.end(), my_min);
    ans[2] = it->first;
    map.erase(it);

    std::cout << "result: " << ans[0] * ans[1] * ans[2] << '\n';

    return 0;
}
