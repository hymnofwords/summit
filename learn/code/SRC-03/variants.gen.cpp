#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937_64 rng(stoull(argv[1]));
    int t = 1 + rng() % 4;
    cout << t << "\n";
    for (int k = 0; k < t; k++) {
        int mode = rng() % 4;
        int n = 1 + rng() % 40;
        if (mode == 0) {                                        // peak: distinct values, rising then falling
            set<long long> s; while ((int)s.size() < n) s.insert((long long)(rng() % 1000) - 500);
            vector<long long> v(s.begin(), s.end()); shuffle(v.begin(), v.end(), rng);
            int top = rng() % n; long long mx = *max_element(v.begin(), v.end());
            v.erase(find(v.begin(), v.end(), mx));
            vector<long long> left(v.begin(), v.begin() + top), right(v.begin() + top, v.end());
            sort(left.begin(), left.end()); sort(right.rbegin(), right.rend());
            cout << "peak " << n; for (auto x : left) cout << ' ' << x; cout << ' ' << mx; for (auto x : right) cout << ' ' << x; cout << "\n";
        } else if (mode == 1) {                                 // rotated sorted distinct
            set<long long> s; while ((int)s.size() < n) s.insert((long long)(rng() % 1000000) - 500000);
            vector<long long> v(s.begin(), s.end()); rotate(v.begin(), v.begin() + rng() % n, v.end());
            cout << "rotmin " << n; for (auto x : v) cout << ' ' << x; cout << "\n";
        } else if (mode == 2) {                                 // gallop on sorted values with repeats
            vector<long long> v(n); for (auto& x : v) x = (long long)(rng() % 60) - 30; sort(v.begin(), v.end());
            long long x = (long long)(rng() % 70) - 35;
            cout << "gallop " << n << ' ' << x; for (auto y : v) cout << ' ' << y; cout << "\n";
        } else {                                                // prefix on sorted words over a small alphabet
            n = rng() % 15; auto word = [&]() { string w; int len = 1 + rng() % 4; for (int i = 0; i < len; i++) w += char('a' + rng() % 3); return w; };
            vector<string> w(n); for (auto& s : w) s = word(); sort(w.begin(), w.end());
            string p = word();
            cout << "prefix " << n << ' ' << p; for (auto& s : w) cout << ' ' << s; cout << "\n";
        }
    }
}
