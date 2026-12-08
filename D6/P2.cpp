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
using Point = std::pair<int,int>;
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

int manhattan(Point p1, Point p2) {
    return std::abs(p1.first-p2.first) + std::abs(p1.second-p2.second);
}

int main() {
    std::string filename = "input.txt";
    std::ifstream infile(filename);
    Graph g;

    std::unordered_map<vertexId, std::pair<int,int>> coords = {
        {"1", {47,30}},
        {"2", {29,59}},
        {"3", {56,35}}
    };
    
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

    std::unordered_map<vertexId, int> tri;
    for (auto id : {"1","2","3"}) {
        tri[id] = bfs(id, g).at("2026");
    }
    auto min = std::ranges::min_element(tri, {}, [](auto& e){
        return e.second;
    });

    std::vector<Point> sign = {
        { 1, 1},
        { 1,-1},
        {-1, 1},
        {-1,-1}
    };

    Point point;
    for (int dx = 0; dx <= min->second; ++dx) {
        int dy = min->second - dx;
        for (int i = 0; i < 4; ++i) {
            point.first  = coords[min->first].first + (sign[i].first * dx);
            point.second = coords[min->first].second + (sign[i].second * dy);

            bool intersect = true;
            for (auto it = tri.begin(); it != tri.end(); ++it) {
                if (it == min) continue;
                int distance = it->second;
                if (distance != manhattan(point, coords[it->first])) {
                    intersect = false;
                    break;
                }
            }
            if (intersect == true) {
                std::cout << point.first << "," << point.second << std::endl;
            }
        }
    }

    return 0;
}