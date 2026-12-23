#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int t = 1 + int(rng() % 5);
    int big = rng() % 4 == 0 ? 1000000000 : 20;
    cout << t << "\n";
    while (t--) {
        int n = 1 + int(rng() % 8);
        cout << n << "\n";
        for (int i = 0; i < n; i++) cout << int(rng() % unsigned(2 * big + 1)) - big << " ";
        cout << "\n";
    }
}
