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
            auto tree2 = *it2; //r+dr, c+dc
            int dx = tree2.first - tree1.first;
            int dy = tree2.second - tree1.second;
            //stepvector 1 <dx, dy> from tree1 to tree2 for stepvector2 from tree2 to tree3 to be 90degrees we need it to be <dy, -dx>
            //that causes dot product to be dx.dy + dy(-dx) = 0 (90deg)
            //tree3 to tree4 would then be <-dx, -dy>
            //tree1 = x,y
            //tree2 = x+dx, y+dy                            stepvector 1 < dx,  dy>
            //tree3 = x+dx+dy, y+dy-dx                      stepvector 2 < dy, -dx>
            //tree4 = x+dx+dy-dx, y+dy-dx-dy => x+dy, y-dx  stepvector 3 <-dx, -dy>
            auto tree3 = std::make_pair(tree2.first + dy, tree2.second - dx);
            auto tree4 = std::make_pair(tree1.first + dy, tree1.second - dx);
            if (tree1 < tree4 && trees_set.contains(tree3) && trees_set.contains(tree4)) numSq++;
        }
    }
    std::cout << numSq << std::endl;
    return 1;
}