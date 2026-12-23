#include <bits/stdc++.h>
using namespace std;
int main() {
    int r = 2, b = 3;
    printf("Urn with 2 red and 3 blue balls: one row per leaf of the tree.\n\n| first red on draw | earlier draws | path probability | winner |\n|:---:|:---|:---:|:---:|\n");
    long long num = 1, den = 1;
    for (int k = 0; k <= b; ++k) {
        long long p = num * r, q = den * (r + b - k), g = gcd(p, q);
        string path; for (int i = 0; i < k; ++i) path += "blue ";
        printf("| %d | %s| %lld/%lld | player %d |\n", k + 1, path.empty() ? "none " : path.c_str(), p / g, q / g, k % 2 + 1);
        num *= b - k; den *= r + b - k;
        long long h = gcd(num, den); num /= h; den /= h;
    }
}
