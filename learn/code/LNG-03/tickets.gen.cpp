#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    auto r = [&](int lo, int hi) { return int(lo + rng() % unsigned(hi - lo + 1)); };
    int a = r(0, 30), c = r(0, 30), pa = r(1, 40), pc = r(1, 40);
    int total = a * pa + c * pc;
    cout << a << (rng() % 2 ? " " : "\n") << c << "\n" << pa << "  " << pc << "\n" << total + r(0, 50) << "\n";
}
