#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using u64 = unsigned long long;
using u128 = unsigned __int128;
int main(int, char** argv) {
    mt19937 rng(atoi(argv[1]));
    auto R = [&](int a, int b) { return a + (int)(rng() % (unsigned)(b - a + 1)); };
    int D;
    do D = R(2, 60); while (D == 4 || D == 9 || D == 16 || D == 25 || D == 36 || D == 49);
    cout << D << " " << R(1, 100) << " " << R(2, 1000000007) << "\n";
}
