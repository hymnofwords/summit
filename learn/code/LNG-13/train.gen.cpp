#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937 rng(argc > 1 ? (unsigned)stoul(argv[1]) : 42u);
    auto R = [&](int a, int b) { return uniform_int_distribution<int>(a, b)(rng); };
    int q = R(1, 14);
    cout << q << "\n";
    vector<int> in, out(20);
    iota(out.begin(), out.end(), 1);
    shuffle(out.begin(), out.end(), rng);
    while (q--) {
        if (!in.empty() && R(0, 2) == 0) {
            int i = R(0, (int)in.size() - 1);
            cout << "D " << in[i] << "\n";
            out.push_back(in[i]);
            in.erase(in.begin() + i);
        } else {
            int x = out.back();
            out.pop_back();
            cout << "I " << x << " " << (in.empty() || R(0, 3) == 0 ? 0 : in[R(0, (int)in.size() - 1)]) << "\n";
            in.push_back(x);
        }
    }
}
