#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    cout << 1 + rng() % 12 << " " << rng() % 1000 << " " << rng() % 60 << "\n";
}
