#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Nine pushes into an array that doubles when full.\n\n| push | capacity before | elements copied | capacity after | total copies |\n|:---:|:---:|:---:|:---:|:---:|\n");
    int cap = 1, total = 0;
    for (int n = 1; n <= 9; ++n) {
        int before = cap, copied = 0;
        if (n - 1 == cap) copied = n - 1, cap *= 2;
        total += copied;
        printf("| %d | %d | %d | %d | %d |\n", n, before, copied, cap, total);
    }
    printf("\n%d copies for 9 pushes, below 2 x 9 = 18.\n", total);
}
