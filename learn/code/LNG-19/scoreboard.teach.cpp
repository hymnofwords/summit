// scoreboard: n teams "name solved penalty" (names are distinct). Order: more solved first, then smaller
// penalty, then name in alphabetical order. Print "rank name solved penalty" in that order.
// A team's rank is 1 + the number of teams with a strictly better (solved, penalty) pair, so ties share a rank.
#include <bits/stdc++.h>
using namespace std;

// [region solve]
using Row = tuple<int, long long, string>;           // (solved, penalty, name)

vector<string> board(vector<Row> rows) {
    sort(rows.begin(), rows.end(), [](const Row& a, const Row& b) {
        const auto& [sa, pa, na] = a;                 // structured bindings: three names for one tuple
        const auto& [sb, pb, nb] = b;
        if (sa != sb) return sa > sb;                 // more solved first
        if (pa != pb) return pa < pb;                 // then the smaller penalty
        return na < nb;                               // then alphabetical
    });
    vector<string> lines;
    int rank = 0;
    for (size_t i = 0; i < rows.size(); ++i) {
        auto [solved, penalty, name] = rows[i];
        bool tied = i > 0 && get<0>(rows[i - 1]) == solved && get<1>(rows[i - 1]) == penalty;
        if (!tied) rank = (int)i + 1;                 // a new rank starts at the position, so ties skip numbers
        lines.push_back(to_string(rank) + " " + name + " " + to_string(solved) + " " + to_string(penalty));
    }
    return lines;
}
// [endregion]

int main() {
    int n;
    scanf("%d", &n);
    vector<Row> rows;
    for (int i = 0; i < n; ++i) {
        char buf[64];
        int s;
        long long p;
        scanf("%63s %d %lld", buf, &s, &p);
        rows.emplace_back(s, p, buf);
    }
    for (const auto& l : board(rows)) puts(l.c_str());
}
