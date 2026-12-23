#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int q = 1 + rng() % 40, sz = 0;
    vector<string> out;
    for (int k = 0; k < q; k++) {
        int r = rng() % 10;
        if (sz == 0 || r < 4) { out.push_back("insert " + to_string(rng() % (sz + 1)) + " " + to_string(rng() % 6)); sz++; }
        else if (r < 6) { out.push_back("erase " + to_string(rng() % sz)); sz--; }
        else if (r == 6) out.push_back("reverse");
        else if (r == 7) { out.push_back("dedup"); }
        else out.push_back(rng() % 2 ? "show" : "back");
        if (out.back() == "dedup") { out.push_back("show"); k++; }
    }
    // after a dedup the size is unknown to the generator, so keep later positions safe by re-deriving it:
    // simplest: end every list with show and back, and only use positions from a simulated copy.
    vector<int> s; vector<string> fixed;
    for (auto& line : out) {
        istringstream is(line); string c; is >> c;
        if (c == "insert") { int p, x; is >> p >> x; p = min<int>(p, s.size()); s.insert(s.begin() + p, x); fixed.push_back("insert " + to_string(p) + " " + to_string(x)); }
        else if (c == "erase") { if (s.empty()) continue; int p; is >> p; p %= (int)s.size(); s.erase(s.begin() + p); fixed.push_back("erase " + to_string(p)); }
        else if (c == "dedup") { sort(s.begin(), s.end()); s.erase(unique(s.begin(), s.end()), s.end()); fixed.push_back(c); }
        else if (c == "reverse") { reverse(s.begin(), s.end()); fixed.push_back(c); }
        else fixed.push_back(c);
    }
    fixed.push_back("show"); fixed.push_back("back");
    cout << fixed.size() << "\n";
    for (auto& f : fixed) cout << f << "\n";
}
