#include <algorithm>
#include <iostream>
#include <vector>
int main() {
    std::vector<long long> height = {4, 2, 5, 6, 3, 5}, light = {3, 4, 2, 5, 6, 1};
    const long long rise = 2;
    std::vector<long long> at(7, 0);
    std::cout << "| Lantern | Height, light | Window of heights | Best in window | Chain ending here | Table for heights 2 to 6 |\n|---|---|---|---|---|---|\n";
    for (std::size_t i = 0; i < height.size(); ++i) {
        long long h = height[i], before = 0;
        for (long long v = std::max(0LL, h - rise); v <= h; ++v) before = std::max(before, at[v]);
        long long chain = before + light[i];
        at[h] = std::max(at[h], chain);
        std::cout << "| " << i << " | " << h << ", " << light[i] << " | " << h - rise << " to " << h << " | " << before << " | " << chain << " | ";
        for (int v = 2; v <= 6; ++v) std::cout << at[v] << (v < 6 ? " " : " |\n");
    }
}
