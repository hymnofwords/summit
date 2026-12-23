#include <climits>
#include <iostream>
#include <vector>
int n, m;
long long w, answer = LLONG_MAX;
std::vector<std::vector<long long>> fee;
void go(int i, int dock, long long cost) {
    if (i == n) { if (cost < answer) answer = cost; return; }
    for (int j = dock; j < m; ++j) go(i + 1, j, cost + fee[i][j] + (i ? w * (j - dock) : 0));
}
int main() {
    std::cin >> n >> m >> w;
    fee.assign(n, std::vector<long long>(m));
    for (auto& row : fee) for (auto& v : row) std::cin >> v;
    go(0, 0, 0);
    std::cout << answer << '\n';
}
