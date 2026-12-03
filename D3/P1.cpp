#include <iostream>
#include <fstream>
#include <string>
#include <set>
#include <vector>
#include <iterator>

int main() {
    std::string filename = "input.txt";
    std::ifstream infile(filename);

    if (!infile.is_open()) {
        std::cerr << "Failed to open file: " << filename;
        return 0;
    }

    int linenum = 0;
    std::string line;
    std::set<std::pair<int, int>> trees_set;

    while (std::getline(infile, line)) {
        for (int c = 0; c < std::ssize(line); ++c) {
            if (line[c] == '#') {
                trees_set.emplace(linenum, c);
            }
        }
        linenum++;
    }

    int numSq = 0;
    for (auto it1 = trees_set.begin(); it1 != trees_set.end(); it1 = std::next(it1)) {
        auto tree1 = *it1; //r,c
        for (auto it2 = std::next(it1); it2 != trees_set.end(); it2 = std::next(it2)) {
            auto tree2 = *it2; //r, c+x
            if (tree1.first != tree2.first) break;
            int len = tree2.second - tree1.second; //x
            if (trees_set.contains({tree1.first+len, tree1.second}) && trees_set.contains({tree1.first+len, tree2.second})) numSq++; //r+x,c r+x,c+x
        }
    }
    std::cout << numSq << std::endl;
    return 1;
}