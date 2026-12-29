#pragma once

#include <iostream>
#include <sstream>
#include <iomanip>
#include <unordered_set>

std::stringstream read_file(std::string_view file_name);

template<typename T>
void print_vector(const std::vector<T>& vec) {
    for (const auto& it : vec) {
        std::cout << it << ' ';
    }
    std::cout << '\n';
}

template<typename Key, typename Value>
void print_map(const std::unordered_map<Key, Value>& map) {
    for (const auto& it : map) {
        std::cout << it.first << ": " << it.second << '\n';
    }
    std::cout << '\n';
}

template<typename Key>
void print_set(const std::unordered_set<Key>& set) {
    for (const auto& element : set) {
        std::cout << element << '\n';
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

template<typename T>
void print_pretty_matrix(const std::vector<std::vector<T>>& vec) {
    if (vec.empty()) {
        return;
    }

    std::size_t max_cols = 0;
    for (const auto& row : vec) {
        max_cols = std::max(max_cols, row.size());
    }

    constexpr int width = 4;

    std::cout << std::setw(width) << "";

    for (std::size_t j = 0; j < max_cols; ++j) {
        std::cout << std::setw(width) << j;
    }
    std::cout << '\n';

    for (std::size_t i = 0; i < vec.size(); ++i) {
        std::cout << std::setw(width) << i;

        for (std::size_t j = 0; j < max_cols; ++j) {
            if (j < vec[i].size()) {
                std::cout << std::setw(width) << vec[i][j];
            } else {
                std::cout << std::setw(width) << "";
            }
        }

        std::cout << '\n';
    }
}
