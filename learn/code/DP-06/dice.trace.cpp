#include <bits/stdc++.h>
using namespace std;
int main() {
    vector<long long> d(9, 0);
    d[0] = 1;
    printf("Dice with faces 1..3. Entry t counts the ways to total t.\n\n| dice | t=0 | 1 | 2 | 3 | 4 | 5 | 6 |\n|:---:|:---:|:---:|:---:|:---:|:---:|:---:|:---:|\n| 0 | 1 | 0 | 0 | 0 | 0 | 0 | 0 |\n");
    for (int die = 1; die <= 2; ++die) {
        vector<long long> pre(10, 0);
        for (int t = 0; t <= 6; ++t) pre[t + 1] = pre[t] + d[t];
        for (int t = 0; t <= 6; ++t) d[t] = pre[t] - pre[max(0, t - 3)];
        printf("| %d |", die);
        for (int t = 0; t <= 6; ++t) printf(" %lld |", d[t]);
        printf("\n");
    }
    printf("\nTwo dice total 4 in %lld ways out of 9.\n", d[4]);
}
