#include <algorithm>
#include <iostream>
#include <vector>
int n;
std::vector<std::vector<int>> all;
std::vector<int> label;
void build(int used) {
    if (static_cast<int>(label.size()) == n) {
        all.push_back(label);
        return;
    }
    for (int g = 0; g <= used; ++g) {
        label.push_back(g);
        build(std::max(used, g + 1));
        label.pop_back();
    }
}
int main() {
    long long index;
    std::cin >> n >> index;
    build(0);
    std::cout << all.size() << '\n';
    for (int g : all[index % static_cast<long long>(all.size())]) std::cout << g << ' ';
    std::cout << '\n';
}
