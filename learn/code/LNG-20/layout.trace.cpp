#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("A 3 by 3 matrix stored row after row: the order of visits in memory.\n\n| visit | by rows: index | by columns: index |\n|:---:|:---:|:---:|\n");
    for (int v = 0; v < 9; ++v) printf("| %d | %d | %d |\n", v + 1, v, (v % 3) * 3 + v / 3);
}
