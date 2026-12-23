#include <iostream>
#include <string>
#include <vector>
int main() {
    std::vector<std::pair<int, int>> pts = {{1, 3}, {2, 1}, {2, 4}, {4, 2}, {5, 5}, {6, 1}};
    std::vector<std::pair<int, int>> ask = {{2, 3}, {4, 2}, {5, 4}, {6, 5}};
    std::vector<int> byY(6, 0);
    std::size_t next = 0;
    std::cout << "| Question (X, Y) | Points poured in now | Counts for y = 1..5 | Answer |\n|---|---|---|---|\n";
    for (auto [X, Y] : ask) {
        std::string added;
        while (next < pts.size() && pts[next].first <= X) {
            auto [x, y] = pts[next++];
            ++byY[y];
            added += "(" + std::to_string(x) + "," + std::to_string(y) + ") ";
        }
        int c = 0;
        for (int y = 1; y <= Y; ++y) c += byY[y];
        std::cout << "| (" << X << ", " << Y << ") | " << added << "| ";
        for (int y = 1; y <= 5; ++y) std::cout << byY[y] << ' ';
        std::cout << "| " << c << " |\n";
    }
}
