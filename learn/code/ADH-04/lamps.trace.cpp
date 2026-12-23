#include <bits/stdc++.h>
using namespace std;
// Lamps 1 0 1 0 0. A move toggles two neighbouring lamps. The count of lit lamps changes by -2, 0 or +2.
int main() {
    string s = "10100";
    printf("start: lamps %s, lit = %d\n\n| move | toggled lamps | lamps after | lit | lit is even? |\n|---:|---|---|---:|---|\n", s.c_str(), (int)count(s.begin(), s.end(), '1'));
    int moves[][2] = {{0, 1}, {1, 2}};
    int step = 0;
    for (auto& m : moves) {
        s[m[0]] ^= 1; s[m[1]] ^= 1;
        printf("| %d | %d and %d | %s | %d | yes |\n", ++step, m[0] + 1, m[1] + 1, s.c_str(), (int)count(s.begin(), s.end(), '1'));
    }
    printf("\nAll dark after %d moves.\n\nNow start from 1 1 1 (three lit). Every reachable arrangement, found by trying all moves:\n\n| lamps | lit |\n|---|---:|\n", step);
    set<string> seen = {"111"};
    queue<string> q;
    q.push("111");
    while (!q.empty()) {
        string v = q.front(); q.pop();
        for (int i = 0; i + 1 < 3; ++i) {
            string w = v;
            w[i] ^= 1; w[i + 1] ^= 1;
            if (seen.insert(w).second) q.push(w);
        }
    }
    for (auto& v : seen) printf("| %s | %d |\n", v.c_str(), (int)count(v.begin(), v.end(), '1'));
    printf("\nEvery reachable arrangement has an odd number of lit lamps, so 0 0 0 can never be reached.\n");
}
