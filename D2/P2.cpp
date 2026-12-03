#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>


int main() {
    const int numWp = 6;
    std::vector<int> weights;

    std::string filename = "input.txt";
    std::ifstream infile(filename);

    std::unordered_map<char, int> umap = 
    {
        {'r', 0},
        {'o', 1},
        {'y', 2},
        {'g', 3},
        {'b', 4},
        {'v', 5}
    };

    if (!infile.is_open()) {
        std::cerr << "Failed to open file: " << filename;
    }

    std::string line;
    std::getline(infile, line);

    for (int n1 = 0; n1 < numWp; ++n1) {
        for (int n2 = 0; n2 < numWp; ++n2) {
            int wt = 0;
            if (n1 == n2) {
                wt = numWp;
            } else if (n1 < n2) {
                wt =  n2 - n1;
            } else {
                wt = numWp + (n2 - n1);
            }
            weights.push_back(wt);
        }
    }

    std::sort(line.begin(), line.end(), [&](auto a, auto b){
        return weights[umap[a]] > weights[umap[b]];
    });

    //n1*numWp + n2 is the index in weights
    int n1 = 0; // red
    int total = 0;
    for (auto c : line) {
        int n2 = umap[c];
        total += weights[n1*numWp + n2];
        n1 = n2;
    }
    std::cout << total << std::endl;
    return 1;
}
