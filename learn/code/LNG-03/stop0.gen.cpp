#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int n = int(rng() % 8);
    for (int i = 0; i < n; i++) {
        int a = int(rng() % 4), b = int(rng() % 4);
        if (a == 0 && b == 0) a = 1;
        cout << a << " " << b << "\n";
    }
    cout << "0 0\n";
    if (rng() % 2) cout << "5 5\n";
}
