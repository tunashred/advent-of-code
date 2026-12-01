#pragma once

#include <iostream>
#include <sstream>

std::stringstream read_file(std::string_view file_name);

template<typename Key, typename Value>
void print_map(const std::unordered_map<Key, Value>& map) {
    for (const auto& it : map) {
        std::cout << it.first << ": " << it.second << '\n';
    }
    std::cout << '\n';
}
