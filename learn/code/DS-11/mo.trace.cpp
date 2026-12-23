#include <bits/stdc++.h>
using namespace std;
int main() {
    string a = "121323";
    vector<pair<int, int>> q = {{4, 5}, {0, 3}, {2, 5}, {1, 2}};
    int block = 2;
    stable_sort(q.begin(), q.end(), [&](auto x, auto y) { if (x.first / block != y.first / block) return x.first < y.first; return (x.first / block & 1) ? x.second > y.second : x.second < y.second; });
    printf("Values 1 2 1 3 2 3 at positions 0 to 5, four queries, blocks of 2.\n\n| query (l, r) | left moves | right moves | distinct values |\n|:---:|:---:|:---:|:---:|\n");
    int L = 0, R = -1, total = 0;
    for (auto [l, r] : q) {
        int a1 = abs(L - l), a2 = abs(R - r); L = l; R = r; total += a1 + a2;
        set<char> s(a.begin() + l, a.begin() + r + 1);
        printf("| (%d, %d) | %d | %d | %zu |\n", l, r, a1, a2, s.size());
    }
    printf("\nTotal pointer moves: %d.\n", total);
}
