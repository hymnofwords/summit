#include <bits/stdc++.h>
using namespace std;
int main(int, char** argv) {
    mt19937 rng(stoul(argv[1]));
    int lines = 1 + int(rng() % 5);
    for (int i = 0; i < lines; i++) {
        int k = int(rng() % 6);
        for (int j = 0; j < k; j++) cout << (j ? " " : "") << int(rng() % 201) - 100;
        if (rng() % 5 == 0) cout << " ";
        if (i + 1 < lines || rng() % 2) cout << "\n";
    }
}
