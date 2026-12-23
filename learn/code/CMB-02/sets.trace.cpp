#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Numbers 1..30 that are divisible by 2, 3 or 5, grouped by which of the three divide them.\n\n| divisible by exactly | numbers | how many | times counted by 2+3+5 | after subtracting pairs | after adding the triple |\n|:---|:---|:---:|:---:|:---:|:---:|\n");
    const char* name[8] = {"", "2", "3", "2 and 3", "5", "2 and 5", "3 and 5", "2, 3 and 5"};
    int total = 0;
    for (int s : {1, 2, 4, 3, 5, 6, 7}) {
        string list; int c = 0;
        for (int i = 1; i <= 30; ++i)
            if (((i % 2 == 0) | (i % 3 == 0) << 1 | (i % 5 == 0) << 2) == s) list += (c++ ? ", " : "") + to_string(i);
        int k = __builtin_popcount(s), pairs = k * (k - 1) / 2;
        total += c;
        printf("| %s | %s | %d | %d | %d | %d |\n", name[s], list.c_str(), c, k, k - pairs, k - pairs + (k == 3));
    }
    printf("\n%d numbers are divisible by at least one. The last column is 1 in every row.\n", total);
}
