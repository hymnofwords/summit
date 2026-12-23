#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<array<char, 128>> m(n);
    for (int i = 0; i < n; ++i) scanf("%s", m[i].data());
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) {
            if (m[i][j] == '1') {                       // case 1: i and j have met
                for (int k = j + 1; k < n; ++k)
                    if (m[j][k] == '1' && m[i][k] == '1') { printf("%d %d %d CLUB\n", i + 1, j + 1, k + 1); return 0; }
            } else {                                     // case 2: i and j have not met
                for (int k = j + 1; k < n; ++k)
                    if (m[j][k] == '0' && m[i][k] == '0') { printf("%d %d %d STRANGERS\n", i + 1, j + 1, k + 1); return 0; }
            }
        }
    puts("NONE");
}
