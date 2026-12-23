#include <iostream>
#include <vector>
int main() {
    int n, b;
    long long index;
    std::cin >> n >> b >> index;
    // finish[left][used] = ways to label the remaining items and end with exactly b groups
    std::vector<std::vector<long long>> finish(n + 1, std::vector<long long>(n + 2, 0));
    finish[0][b] = 1;
    for (int left = 1; left <= n; ++left)
        for (int used = 0; used + left <= n; ++used)
            finish[left][used] = used * finish[left - 1][used] + finish[left - 1][used + 1];
    if (index >= finish[n][0]) {
        std::cout << -1 << '\n';
        return 0;
    }
    int used = 0;
    for (int left = n - 1; left >= 0; --left) {
        long long each = finish[left][used];
        int g = 0;
        while (g < used && index >= each) {
            index -= each;
            ++g;
        }
        std::cout << g << (left ? ' ' : '\n');
        if (g == used) ++used;
    }
}
