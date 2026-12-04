#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <ranges>
#include <string_view>
#include <algorithm>

bool matches_pattern(std::string& s1, std::string_view s2) {
    size_t len = std::min(s1.size(), s2.size());

    for (size_t i = 0; i < len; ++i) {
        if (s2[i] == '?') continue;
        if (s1[i] == '?') {
            s1[i] = s2[i];
        } else if (s1[i] != s2[i]) {
            return false;
        }
    }
    return true;
}

int main() {
    std::string filename = "input.txt";
    std::ifstream infile(filename);

    if (!infile.is_open()) {
        std::cerr << "Failed to open file: " << filename;
        return 1;
    }

    std::string line;
    int sum = 0;
    while (std::getline(infile, line)) {
        for (size_t chunk_size = 1; chunk_size <= line.size(); ++chunk_size) {
            auto chunks = line | std::views::chunk(chunk_size) | std::views::transform([](auto&& r) { return std::string_view(r); });
            std::string pattern{chunks[0]};
            bool all_match = std::ranges::all_of(chunks | std::views::drop(1), [&](std::string_view s){return matches_pattern(pattern, s);});
            if (all_match) {
                sum += chunk_size;
                break;
            }
        }
    }

    std::cout << sum << std::endl;
    
    return 0;
}