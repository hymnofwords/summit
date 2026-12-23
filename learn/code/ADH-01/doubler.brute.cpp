// ADH-01.04 "From 1 to n by doubling and adding one", brute force: breadth-first search over 1..n.
// Numbers never need to pass n, because both moves only make a number bigger.
#include <iostream>
#include <queue>
#include <vector>

int main() {
    int n;
    std::cin >> n;
    std::vector<int> dist(n + 1, -1);
    std::queue<int> q;
    dist[1] = 0;
    q.push(1);
    while (!q.empty()) {
        int x = q.front();
        q.pop();
        for (long long y : {2LL * x, (long long)x + 1})
            if (y <= n && dist[y] < 0) { dist[y] = dist[x] + 1; q.push((int)y); }
    }
    std::cout << dist[n] << '\n';
    return 0;
}
