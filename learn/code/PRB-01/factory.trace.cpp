#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("10,000 items from two machines.\n\n| machine | items | defective | good |\n|:---:|:---:|:---:|:---:|\n");
    int items[2] = {6000, 4000}, pct[2] = {1, 3}, bad = 0;
    for (int i = 0; i < 2; ++i) { int d = items[i] * pct[i] / 100; bad += d; printf("| %c | %d | %d | %d |\n", 'A' + i, items[i], d, items[i] - d); }
    printf("| total | 10000 | %d | %d |\n\nOf the %d defective items, 60 are from A and 120 from B.\n", bad, 10000 - bad, bad);
}
