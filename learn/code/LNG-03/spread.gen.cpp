#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int n = 1 + int(rng() % 10); int big = rng() % 3 == 0 ? 1000000000 : 40;
    cout << n << "\n";
    for (int i = 0; i < n; i++) cout << int(rng() % unsigned(2 * big + 1)) - big << " ";
    cout << "\n";
}
