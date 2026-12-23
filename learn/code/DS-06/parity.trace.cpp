#include <bits/stdc++.h>
using namespace std;
// Parity DSU on six players. Rivals must be on opposite sides.
int p[7], sz[7], fl[7];
pair<int, int> find(int x) {
    if (p[x] == x) return {x, 0};
    auto [r, s] = find(p[x]);
    fl[x] ^= s; p[x] = r;
    return {r, fl[x]};
}
string st() {
    string a, b;
    for (int i = 1; i <= 6; ++i) a += to_string(p[i]) + " ";
    for (int i = 1; i <= 6; ++i) b += to_string(fl[i]) + " ";
    return "| " + a + "| " + b + "|";
}
int main() {
    for (int i = 1; i <= 6; ++i) p[i] = i, sz[i] = 1, fl[i] = 0;
    printf("Six players. Each rivalry puts its two players on opposite sides. The table shows parent[1..6] and flip[1..6], where flip is 0 if a player is on the same side as their parent and 1 if on the opposite side.\n\n");
    printf("| step | rivalry | result | parent | flip |\n|:---:|:---:|:---|:---:|:---:|\n");
    int step = 0, first = 0;
    for (auto [a, b] : vector<pair<int, int>>{{1, 2}, {3, 4}, {2, 3}, {5, 6}, {1, 4}, {1, 3}}) {
        auto [ra, sa] = find(a); auto [rb, sb] = find(b);
        string res;
        if (ra == rb) {
            if (sa != sb) res = "already on opposite sides: fine";
            else { res = "SAME side already: odd cycle"; if (!first) first = step + 1; }
        } else {
            if (sz[ra] < sz[rb]) { swap(ra, rb); swap(sa, sb); }
            p[rb] = ra; fl[rb] = sa ^ sb ^ 1; sz[ra] += sz[rb];
            res = "joined: root " + to_string(rb) + " goes under root " + to_string(ra);
        }
        printf("| %d | %d-%d | %s %s\n", ++step, a, b, res.c_str(), st().c_str());
    }
    printf("\nThe first five rivalries fit two sides. Rivalry 6 asks players 1 and 3 to be opposite, but rivalries 1 and 3 already put them on the same side (1 opposite 2, 2 opposite 3). The first impossible rivalry is number %d.\n", first);
}
