#include <bits/stdc++.h>
using namespace std;
struct R { int c, g; string name; };
bool strictlyBefore(const R& a, const R& b) { return a.c < b.c || (a.c == b.c && a.g > b.g); }
int main() {
    int n;
    cin >> n;
    vector<R> out;
    for (int i = 0; i < n; ++i) {
        R r;
        cin >> r.c >> r.g >> r.name;
        size_t pos = out.size();
        while (pos > 0 && strictlyBefore(r, out[pos - 1])) --pos;     // insertion sort: a new record passes only strictly later ones
        out.insert(out.begin() + pos, r);
    }
    for (auto& r : out) cout << r.c << ' ' << r.g << ' ' << r.name << '\n';
}
