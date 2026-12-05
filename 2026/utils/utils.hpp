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

template<typename T>
void print_matrix(const std::vector<std::vector<T>> vec) {
    for (const auto& line : vec) {
        for (const auto& elem : line) {
            std::cout << elem << " ";
        }
        std::cout << '\n';
    }
}
