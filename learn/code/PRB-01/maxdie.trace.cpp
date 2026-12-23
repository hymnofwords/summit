#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Two six-sided dice: the larger face.\n\n| v | rolls with max at most v | rolls with max exactly v | probability |\n|:---:|:---:|:---:|:---:|\n");
    for (int v = 1; v <= 6; ++v) printf("| %d | %d | %d | %d/36 |\n", v, v * v, v * v - (v - 1) * (v - 1), v * v - (v - 1) * (v - 1));
}
