#include <bits/stdc++.h>
using namespace std;
int main() {
    array<int, 9> b{1, 2, 3, 4, 0, 6, 7, 5, 8};
    cout << "Board 123 / 406 / 758.\n\n| tile | home | now | distance |\n|:---:|:---:|:---:|:---:|\n";
    int total = 0;
    for (int i = 0; i < 9; ++i) {
        if (!b[i]) continue;
        int t = b[i], d = abs((t - 1) / 3 - i / 3) + abs((t - 1) % 3 - i % 3);
        total += d;
        if (d) cout << "| " << t << " | cell " << t - 1 << " | cell " << i << " | " << d << " |\n";
    }
    cout << "| all others | | | 0 |\n| total | | | " << total << " |\n";
}
