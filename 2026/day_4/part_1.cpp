#include <iostream>
#include <sstream>

#include "utils.hpp"

std::string unique_substr(const std::string_view barcode) {
    std::string uniques;
    for (char c : barcode) {
        if (uniques.find(c) == std::string::npos && c != '?') {
            uniques.append(1, c);
        }
    }

    return uniques;
}

bool validate_pattern(const std::string_view barcode, const std::string_view filler) {
    size_t i = 0,
        j = 0;

    while (i < barcode.size()) {
        if (barcode[i] != '?' && barcode[i] != filler[j]) {
            return false;
        }

        i++;
        j++;
        if (j >= filler.size()) {
            j = 0;
        }
    }
    return true;
}

bool combo(std::string& filler, size_t target_len, const std::string& available_instructions, const std::string& barcode) {
    if (filler.size() == target_len) {
        if (validate_pattern(barcode, filler)) {
            return true;
        }

        return false;
    }

    for (char c : available_instructions) {
        filler.push_back(c);
        
        // optimization: checking if last added character will match its repeating positions in the barcode
        bool skip = false;
        for (size_t i = filler.size() - 1; i < barcode.size(); i += target_len) {
            if (barcode[i] != '?' && barcode[i] != filler.back()) {
                skip = true;
                break;
            }
        }

        if (!skip && combo(filler, target_len, available_instructions, barcode)) {
            return true;
        }

        filler.pop_back();
    }
    return false;
}

int main() {
    std::stringstream stream{read_file("../../day_4/in.input")};
    std::string line;
    
    std::string unique;
    std::string filler;
    std::string barcode;
    int ans = 0;

    while (std::getline(stream, line)) {
        unique = unique_substr(line);
        if (unique.empty()) {
            ans++;
        } else {
            for (size_t i = 1; i <= line.size(); i++) {
                if (combo(filler, i, unique, line)) {
                    break;
                }
            }
            ans += filler.size();
        }
        filler.clear();
    }

    std::cout << "instructions: " << ans << '\n';

    return 0;
}
