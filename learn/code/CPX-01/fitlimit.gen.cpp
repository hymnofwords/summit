#include <bits/stdc++.h>
using namespace std;
int main(int argc, char** argv) {
    mt19937_64 rng(argc > 1 ? stoull(argv[1]) : 42u);
    auto R = [&](long long a, long long b) { return uniform_int_distribution<long long>(a, b)(rng); };
    const char* names[] = {"n", "nlogn", "n2", "n3", "2^n", "n!"};
    int q = (int)R(1, 6);
    cout << q << "\n";
    for (int i = 0; i < q; ++i) {
        long long top = R(1, 3) == 1 ? 3000000 : R(1, 200);
        cout << names[R(0, 5)] << " " << R(1, top) << "\n";
    }
}
