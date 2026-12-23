#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int n = 1 + int(rng() % 6);
    cout << n << (rng() % 4 == 0 ? " \n" : "\n");       // sometimes a space after the number
    for (int i = 0; i < n; i++) {
        int len = int(rng() % 15);                       // sometimes an empty line
        for (int j = 0; j < len; j++) cout << (rng() % 4 == 0 ? ' ' : char('a' + rng() % 26));
        cout << "\n";
    }
}
