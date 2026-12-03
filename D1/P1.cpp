#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>

int main() {
    std::string filename = "input.txt";
    std::ifstream infile(filename);

    if (!infile.is_open()) {
        std::cerr << "Failed to open file: " << filename;
    }

    std::string line;
    std::unordered_map<int, int> mdesu;
    while (std::getline(infile, line)) {
        mdesu[std::stoi(line)]++;
    }

    std::vector<std::pair<int, int>> keyval_vec(mdesu.cbegin(), mdesu.cend());
    mdesu.clear();
    
    std::sort(keyval_vec.begin(), keyval_vec.end(), [](auto a, auto b) {
        return a.second > b.second;
    });

    std::cout << keyval_vec[0].first * keyval_vec[1].first * keyval_vec[2].first;

    return 1;
}