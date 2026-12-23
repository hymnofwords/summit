#include <bits/stdc++.h>
using namespace std;
// The chains i, i + (i & -i), ... for n = 13.
int main() {
    int n = 13;
    printf("| start i | chain (stops when it passes 13) | hops |\n|---:|---|---:|\n");
    for (int i = 1; i <= 13; ++i) {
        string s; int count = 0;
        for (int j = i; j <= n; j += j & -j) { s += (s.empty() ? "" : " -> ") + to_string(j); ++count; }
        printf("| %d | %s | %d |\n", i, s.c_str(), count);
    }
}
