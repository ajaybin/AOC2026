#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <ranges>
#include <algorithm>
#include <queue>

using vertexId = std::string;
using Graph = std::unordered_map<vertexId, std::vector<vertexId>>;
using namespace std::literals;

std::unordered_map<vertexId, int> bfs(const vertexId& start, Graph& g) {
    std::unordered_map<vertexId, int> distance{{start, 0}};
    std::queue<std::string> q;
    q.push(start);

    while (!q.empty()) {
        auto n = q.front();
        q.pop();
        for (const auto& next : g.at(n)) {
            if (distance.try_emplace(next, distance.at(n)+1).second) {
                q.push(next);
            }
        }
    }
    return distance;
}

int main() {
    std::string filename = "input.txt";
    std::ifstream infile(filename);
    Graph g;

    if (!infile.is_open()) {
        std::cerr << "Failed to open file: " << filename;
        return 1;
    }

    std::string line;
    while (std::getline(infile, line)) {
        if (auto dash = line.find('-'); dash != std::string_view::npos) {
            auto from = line.substr(0, dash);
            auto targets = line.substr(dash+1);

            for (auto t : std::views::split(targets, ","sv)) {
                g[from].emplace_back(t.begin(), t.end());
                g[std::string(t.begin(), t.end())].push_back(from);
            }
        }
    }

    std::unordered_map<vertexId, int> farthest;
    for (const auto& [id, neighbors] : g) {
        if (neighbors.size() != 2) continue;
        for (auto& [v, distance] : bfs(id, g)) {
            farthest[v] = std::max(farthest[v], distance);
        }
    }

    auto mid = std::ranges::min_element(farthest, [](const auto a, const auto b) {
        return a.second < b.second;
    });

    std::cout << mid->first;
    return 0;
}