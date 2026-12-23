#include <bits/stdc++.h>
using namespace std;
int main() {
    set<int> s = {10, 20, 30, 40};
    auto show = [&](set<int>::iterator it) { return it == s.end() ? string("end") : to_string(*it); };
    cout << "| x | lower_bound(x) | upper_bound(x) | ceil (smallest >= x) | floor (largest <= x) |\n|---:|---:|---:|---:|---:|\n";
    for (int x : {5, 10, 15, 20, 35, 40, 45}) {
        auto lo = s.lower_bound(x), hi = s.upper_bound(x);
        string ceilS = lo == s.end() ? "none" : to_string(*lo);
        string floorS = hi == s.begin() ? "none" : to_string(*prev(hi));
        cout << "| " << x << " | " << show(lo) << " | " << show(hi) << " | " << ceilS << " | " << floorS << " |\n";
    }
}
