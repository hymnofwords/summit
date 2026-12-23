// Prints the traces for ADH-01.04. The input names the part:
//   back45   the walk back from 45 to 1, then the same moves read forwards
//   table    fewest moves for n = 1..16 by breadth-first search and by walking back
//   mod3     the sample 4 9 5 7 12 2: remainders, counts, formula and brute force
#include <cstdio>
#include <iostream>
#include <queue>
#include <string>
#include <vector>

long long back(long long n) {
    long long m = 0;
    while (n > 1) { n = n % 2 == 0 ? n / 2 : n - 1; m++; }
    return m;
}

int main() {
    std::string part;
    std::cin >> part;
    if (part == "back45") {
        long long n = 45;
        std::vector<long long> path = {n};
        std::printf("| Number | Even or odd | Undo |\n|---:|---|---|\n");
        while (n > 1) {
            bool even = n % 2 == 0;
            std::printf("| %lld | %s | %s |\n", n, even ? "even" : "odd", even ? "halve (undo a doubling)" : "subtract 1 (undo an add)");
            n = even ? n / 2 : n - 1;
            path.push_back(n);
        }
        std::printf("| 1 | | start |\n\nMoves: %d. Forwards:", (int)path.size() - 1);
        for (size_t i = path.size(); i-- > 0;) std::printf(" %lld%s", path[i], i ? " ->" : "");
        std::printf("\n");
    } else if (part == "table") {
        int N = 16;
        std::vector<int> dist(N + 1, -1);
        std::queue<int> q;
        dist[1] = 0;
        q.push(1);
        while (!q.empty()) {
            int x = q.front();
            q.pop();
            for (int y : {2 * x, x + 1}) if (y <= N && dist[y] < 0) { dist[y] = dist[x] + 1; q.push(y); }
        }
        std::printf("| n | BFS | Walking back |\n|---:|---:|---:|\n");
        for (int n = 1; n <= N; n++) std::printf("| %d | %d | %lld |\n", n, dist[n], back(n));
    } else if (part == "mod3") {
        std::vector<long long> a = {4, 9, 5, 7, 12, 2};
        long long cnt[3] = {0, 0, 0}, brute = 0;
        std::printf("| Value | Remainder mod 3 |\n|---:|---:|\n");
        for (long long x : a) { cnt[x % 3]++; std::printf("| %lld | %lld |\n", x, x % 3); }
        for (size_t i = 0; i < a.size(); i++)
            for (size_t j = i + 1; j < a.size(); j++) brute += (a[i] + a[j]) % 3 == 0;
        std::printf("\nCounts: r0 = %lld, r1 = %lld, r2 = %lld. Formula: %lld*%lld/2 + %lld*%lld = %lld. Brute force: %lld.\n",
                    cnt[0], cnt[1], cnt[2], cnt[0], cnt[0] - 1, cnt[1], cnt[2], cnt[0] * (cnt[0] - 1) / 2 + cnt[1] * cnt[2], brute);
    }
    return 0;
}
