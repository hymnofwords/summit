#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
// Compress the ends of four segments [l, r) and count the cover on each stretch between neighbouring ends.
int main() {
    vector<pair<ll, ll>> seg = {{100, 5000}, {2000, 9000000}, {100, 2000}, {4000000, 9000000}};
    vector<ll> xs;
    for (auto [l, r] : seg) { xs.push_back(l); xs.push_back(r); }
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    int m = (int)xs.size();
    vector<int> diff(m + 1, 0);
    for (auto [l, r] : seg) {
        ++diff[lower_bound(xs.begin(), xs.end(), l) - xs.begin()];
        --diff[lower_bound(xs.begin(), xs.end(), r) - xs.begin()];
    }
    cout << "| id | coordinate | diff[id] | cover on [this, next) | length of that stretch |\n|---:|---:|---:|---:|---:|\n";
    int run = 0;
    for (int i = 0; i < m; ++i) {
        run += diff[i];
        cout << "| " << i << " | " << xs[i] << " | " << diff[i] << " | " << (i + 1 < m ? to_string(run) : string("-")) << " | " << (i + 1 < m ? to_string(xs[i + 1] - xs[i]) : string("-")) << " |\n";
    }
}
