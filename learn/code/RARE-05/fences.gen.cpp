#include <algorithm>
#include <iostream>
#include <random>
#include <string>
#include <vector>

int main(int, char** argv) {
    std::mt19937 rng(unsigned(std::stoul(argv[1])));
    auto pick = [&](int k) { return int(rng() % unsigned(k)); };
    int size = 2 + pick(9);
    std::vector<std::string> fences;
    for (int upright = 0; upright < 2; ++upright)
        for (int line = 0; line <= size; ++line) {
            int at = pick(3);
            while (at < size) {
                int end = std::min(size, at + 1 + pick(size));
                if (pick(3)) {
                    std::string a = std::to_string(at), b = std::to_string(end), c = std::to_string(line);
                    fences.push_back(upright ? c + " " + a + " " + c + " " + b : a + " " + c + " " + b + " " + c);
                }
                at = end + 1;  // fences in one line keep a gap
            }
        }
    std::cout << fences.size() << '\n';
    for (const std::string& f : fences) std::cout << f << '\n';
}
