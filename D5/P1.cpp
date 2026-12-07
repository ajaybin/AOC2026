#include <iostream>
#include <fstream>
#include <string>
#include <unordered_set>
#include <vector>
#include <ranges>


int to_octal(int input) {
    int output = 0;
    int place = 1;
    while (input != 0) {
        output += (input%8) * place;
        input /= 8;
        place *= 10;
    }
    return output;
}

int operate(int& val, std::string_view s) {
    if (s == "[NULL]") {
        return val;
    } else if (s == "[oct]") {
        return to_octal(val);
    } else if (s == "[bksp]") {
        return val/10;
    } else {
        s.remove_prefix(1);
        s.remove_suffix(1);
        if (s.starts_with('*')) {
            val *= s[1] - '0';
        } else if (s.starts_with('/')) {
            val /= s[1] - '0';
        } else if (s.contains("->")) {
            std::string val_s = std::to_string(val);
            for (auto i = 0; i < val_s.size(); ++i) {
                if (val_s[i] == s[0]) val_s[i] = s[3];
            }
            val = std::stoi(val_s);
        } else {
            return std::stoi(std::to_string(val) + std::string{s});
        }
        return val;
    }
}

int main() {

    std::string filename = "input.txt";
    std::ifstream infile(filename);
    std::vector<std::string_view> sv_v;
    std::unordered_set<int> result;
    int total = 0;

    if (!infile.is_open()) {
        std::cerr << "Failed to open file: " << filename;
        return 1;
    }

    std::string line;
    std::getline(infile, line);


    for (const auto word : std::views::split(line, ' ')) {
        std::string_view sv(word);
        sv_v.push_back(sv);
    }
    sv_v.push_back("[NULL]");

    for (auto it1 = sv_v.cbegin(); it1 != sv_v.cend(); ++it1) {
        for (auto it2 = sv_v.cbegin(); it2 != sv_v.cend(); ++it2) {
            for (auto it3 = sv_v.cbegin(); it3 != sv_v.cend(); ++it3) {
                int val = 0;
                val = operate(val, *it1);
                val = operate(val, *it2);
                val = operate(val, *it3);
                if (auto [it, inserted] = result.emplace(val); inserted) {
                    total += val;
                }
            }
        }
    }
    std::cout << total << std::endl;
    return 0;
}
