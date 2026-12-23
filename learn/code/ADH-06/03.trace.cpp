#include <bits/stdc++.h>
using namespace std;
int main() {
    struct K { char name; int w, s; };
    vector<K> a{{'A', 7, 2}, {'B', 2, 4}, {'C', 4, 9}, {'D', 3, 1}};
    ranges::sort(a, {}, [](const K& k) { return k.w + k.s; });
    cout << "| Place from top | Crate | Weight | Strength | w + s | Load above | Strain | Worst so far |\n|---|---|---|---|---|---|---|---|\n";
    int above = 0, worst = INT_MIN, i = 0;
    for (auto [name, w, s] : a) {
        worst = max(worst, above - s);
        cout << "| " << ++i << " | " << name << " | " << w << " | " << s << " | " << w + s << " | " << above << " | " << above - s << " | " << worst << " |\n";
        above += w;
    }
}
