#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("The matrix a[r][c] = (2r - c)^2 for 4 rows and 7 columns, columns counted from 0.\n\n| row | values | leftmost minimum |\n|:---:|:---|:---:|\n");
    for (int r = 0; r < 4; ++r) {
        string s; int best = 0;
        for (int c = 0; c < 7; ++c) { s += to_string((2 * r - c) * (2 * r - c)) + " "; if ((2 * r - c) * (2 * r - c) < (2 * r - best) * (2 * r - best)) best = c; }
        printf("| %d | %s| %d |\n", r, s.c_str(), best);
    }
}
