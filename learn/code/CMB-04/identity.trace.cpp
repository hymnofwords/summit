#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Summing down column k = 2 of Pascal's triangle.\n\n| row i | C(i,2) | running total | C(i+1,3) |\n|:---:|:---:|:---:|:---:|\n");
    int run = 0;
    for (int i = 2; i <= 6; ++i) {
        int c = i * (i - 1) / 2; run += c;
        printf("| %d | %d | %d | %d |\n", i, c, run, (i + 1) * i * (i - 1) / 6);
    }
}
