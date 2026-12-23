#include <bits/stdc++.h>
using namespace std;
// Each operation adds 1 to every number except the chosen one. Numbers: 4 7 5. Goal: all equal.
int main() {
    vector<int> a = {4, 7, 5};
    int n = (int)a.size();
    auto gaps = [&](const vector<int>& v) { int lo = *min_element(v.begin(), v.end()), s = 0; for (int x : v) s += x - lo; return s; };
    printf("numbers: 4 7 5. Total gap above the smallest = %d.\n\n| step | chosen | numbers after | total gap above the smallest |\n|---:|---:|---|---:|\n", gaps(a));
    printf("| 0 | - | %d %d %d | %d |\n", a[0], a[1], a[2], gaps(a));
    vector<int> choose = {1, 1, 2, 1};
    for (size_t step = 0; step < choose.size(); ++step) {
        for (int j = 0; j < n; ++j) if (j != choose[step]) ++a[j];
        printf("| %zu | number %d | %d %d %d | %d |\n", step + 1, choose[step] + 1, a[0], a[1], a[2], gaps(a));
    }
    printf("\nAll equal after 4 operations. Every operation lowered the total gap by exactly 1, and the gap started at 4.\n");
}
