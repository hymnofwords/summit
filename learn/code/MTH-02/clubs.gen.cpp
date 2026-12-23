#include <bits/stdc++.h>
using namespace std;

int main(int, char** argv) {
    mt19937_64 rng(atoll(argv[1]) * 7727 + 11);
    int n = rng() % 9 + 1;
    int style = rng() % 4;                                  // 0 random, 1 mostly met, 2 mostly strangers, 3 pentagon-like ring
    vector<string> m(n, string(n, '0'));
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j) {
            bool met;
            if (style == 0) met = rng() % 2;
            else if (style == 1) met = rng() % 8 != 0;
            else if (style == 2) met = rng() % 8 == 0;
            else met = (j - i == 1) || (i == 0 && j == n - 1 && n > 2);
            m[i][j] = m[j][i] = met ? '1' : '0';
        }
    printf("%d\n", n);
    for (auto& row : m) puts(row.c_str());
}
