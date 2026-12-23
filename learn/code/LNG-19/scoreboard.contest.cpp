#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    // [region snippet]
    map<tuple<int, long long, string>, int> board;      // key (-solved, penalty, name): the map sorts for us
    for (int i = 0; i < n; ++i) {
        char buf[64];
        int s;
        long long p;
        scanf("%63s %d %lld", buf, &s, &p);
        board[{-s, p, buf}] = 0;
    }
    int pos = 0, rank = 0;
    int ps = 0;
    long long pp = 0;
    for (auto& [key, unused] : board) {
        auto& [ns, p, name] = key;
        ++pos;
        if (pos == 1 || ns != ps || p != pp) rank = pos;
        ps = ns, pp = p;
        printf("%d %s %d %lld\n", rank, name.c_str(), -ns, p);
    }
    // [endregion]
}
