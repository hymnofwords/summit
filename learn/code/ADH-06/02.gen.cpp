#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int R = 2 + rng() % 4, C = 2 + rng() % 4;
    cout << R << ' ' << C << ' ' << 1 + rng() % R << ' ' << 1 + rng() % C << ' ' << 1 + rng() % R << ' ' << 1 + rng() % C << '\n';
}
