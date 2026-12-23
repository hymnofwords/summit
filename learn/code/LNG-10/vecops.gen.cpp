// Random valid command lists for growvec: pops and reads only when the vector is non-empty.
#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int q = 1 + rng() % 300;
    int sz = 0;
    int pushBias = 2 + rng() % 6;  // some lists grow fast, some hover near empty
    vector<string> out;
    for (int i = 0; i < q; i++) {
        int r = rng() % 10;
        if (sz == 0 || r < pushBias) { out.push_back("push " + to_string((int)(rng() % 2001) - 1000)); sz++; }
        else if (r == 7) { out.push_back("pop"); sz--; }
        else if (r == 8) out.push_back(rng() % 2 ? "back" : "size");
        else if (rng() % 2) out.push_back("get " + to_string(rng() % sz));
        else out.push_back("set " + to_string(rng() % sz) + " " + to_string((int)(rng() % 100)));
    }
    cout << out.size() << "\n";
    for (auto& s : out) cout << s << "\n";
}
