#include <iostream>
#include <fstream>
#include <string>
#include <unordered_set>
#include <vector>
#include <ranges>


int total = 0;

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

int operate(int val, std::string_view s) {
    int newval = val;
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
            newval *= s[1] - '0';
        } else if (s.starts_with('/')) {
            newval /= s[1] - '0';
        } else if (s.contains("->")) {
            std::string val_s = std::to_string(val);
            for (auto i = 0; i < val_s.size(); ++i) {
                if (val_s[i] == s[0]) val_s[i] = s[3];
            }
            newval = std::stoi(val_s);
        } else {
            return std::stoi(std::to_string(val) + std::string{s});
        }
        return newval;
    }
}

void explore(int val, std::unordered_set<int>& visited, std::vector<std::string_view>& commands) {
    if (val > 9999) return;

    if (visited.contains(val)) return;

    visited.insert(val);
    total += val;

    for (auto c : commands) {
        explore(operate(val, c), visited, commands);
    }
}

int main() {

    std::string filename = "input.txt";
    std::ifstream infile(filename);
    std::vector<std::string_view> sv_v;
    std::unordered_set<int> result;
    //int total = 0;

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

    std::unordered_set<int> visited;
    int val = 0;
    explore(val, visited, sv_v);

    std::cout << total << std::endl;
    return 0;
}
