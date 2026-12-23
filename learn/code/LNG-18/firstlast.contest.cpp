#include <bits/stdc++.h>
using namespace std;
int main() {
    int n;
    scanf("%d", &n);
    // [region snippet]
    map<string, int> first, last;
    for (int i = 0; i < n; ++i) {
        char buf[64];
        int s;
        scanf("%63s %d", buf, &s);
        first.emplace(buf, s);                  // does nothing if the name is already there: the first score stays
        last[buf] = s;                          // always overwrites: the last score wins
    }
    for (auto& [name, f] : first) printf("%s %d %d\n", name.c_str(), f, last[name]);
    // [endregion]
}
