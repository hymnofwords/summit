#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("Sum of squares at n = 5 from the samples at 0, 1, 2, 3.\n\n| i | sample y | weight at 5 | term |\n|:---:|:---:|:---:|:---:|");
    double y[4] = {0, 1, 5, 14}, total = 0;
    for (int i = 0; i < 4; ++i) {
        double w = 1;
        for (int j = 0; j < 4; ++j)
            if (j != i) w *= (5.0 - j) / (i - j);
        total += y[i] * w;
        printf("| %d | %.0f | %.0f | %.0f |\n", i, y[i], w, y[i] * w + 0.0);
    }
    printf("| total | | | %.0f |\n", total);
}
