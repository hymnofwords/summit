#include <bits/stdc++.h>
using namespace std;
int main() {
    int c, m; scanf("%d %d", &c, &m);
    unordered_set<long long> in;
    string out;
    while (m--) {
        char t; long long id; scanf(" %c %lld", &t, &id);
        if (t == 'A') {
            if (in.count(id)) out += "ALREADY\n";
            else if ((int)in.size() == c) out += "FULL\n";
            else { in.insert(id); out += "OK\n"; }
        } else out += in.erase(id) ? "BYE\n" : "UNKNOWN\n";
    }
    printf("%s%d\n", out.c_str(), (int)in.size());
}
