#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("| n | floor(n / k) for k = 1..n | different values | integer square root s | s(s+1) | formula |\n|---:|---|---:|---:|---:|---:|\n");
    for (int n = 1; n <= 12; ++n) {
        set<int> seen;
        string list;
        for (int k = 1; k <= n; ++k) { seen.insert(n / k); list += to_string(n / k) + (k < n ? " " : ""); }
        int s = 0;
        while ((s + 1) * (s + 1) <= n) ++s;
        printf("| %d | %s | %d | %d | %d | %d |\n", n, list.c_str(), (int)seen.size(), s, s * (s + 1), n >= s * (s + 1) ? 2 * s : 2 * s - 1);
    }
    printf("\nThe count is 2s when n >= s(s+1) and 2s - 1 when n < s(s+1). Row n = 6: s = 2, and 6 >= 2 * 3, so 4. Row n = 5: s = 2, and 5 < 6, so 3.\n");
}
