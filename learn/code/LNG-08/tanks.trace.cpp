// LNG-08.04 Trace: compares wrong in-place vs right snapshot on [10, 0, 0] for 3 rounds.
#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<long long> bad = {10, 0, 0}, good = {10, 0, 0};
    auto show = [](const vector<long long>& v) {
        return "[" + to_string(v[0]) + ", " + to_string(v[1]) + ", " + to_string(v[2]) + "]";
    };
    cout << "| Round | Wrong in-place | Right snapshot | Total water (both) |\n|---:|---|---|---:|\n";
    cout << "| 0 | " << show(bad) << " | " << show(good) << " | 10 |\n";
    for (int r = 1; r <= 3; r++) {
        for (int i = 0; i + 1 < 3; i++) {
            long long s = bad[i] / 2;
            bad[i] -= s; bad[i + 1] += s;
        }
        vector<long long> nxt = good;
        for (int i = 0; i + 1 < 3; i++) {
            long long s = good[i] / 2;
            nxt[i] -= s; nxt[i + 1] += s;
        }
        good = nxt;
        cout << "| " << r << " | " << show(bad) << " | " << show(good) << " | " << (good[0] + good[1] + good[2]) << " |\n";
    }
}
