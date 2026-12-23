#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    puts("Points (0,0), (1,1), (2,4), asked at t = 10.\n\n| basis | value at 10 | times y |\n|:---:|:---:|:---:|");
    double x[3] = {0, 1, 2}, y[3] = {0, 1, 4}, total = 0;
    for (int i = 0; i < 3; ++i) {
        double w = 1;
        for (int j = 0; j < 3; ++j)
            if (j != i) w *= (10 - x[j]) / (x[i] - x[j]);
        total += w * y[i];
        printf("| L%d | %.0f | %.0f |\n", i, w, w * y[i]);
    }
    printf("| total | | %.0f |\n", total);
}
