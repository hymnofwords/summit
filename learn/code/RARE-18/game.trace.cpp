#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    double a[3] = {3, 0, 5}, b[3] = {1, 4, 2};
    puts("| chance of top row | column 1 | column 2 | column 3 | worst case |\n|:---:|:---:|:---:|:---:|:---:|");
    for (int k = 0; k <= 4; ++k) {
        double p = k / 4.0, v[3], low = 1e9;
        for (int j = 0; j < 3; ++j) v[j] = p * a[j] + (1 - p) * b[j], low = min(low, v[j]);
        printf("| %g | %g | %g | %g | %g |\n", p, v[0], v[1], v[2], low);
    }
}
