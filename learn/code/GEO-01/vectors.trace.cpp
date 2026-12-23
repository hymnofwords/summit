#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Turning the point (3, 1) around the origin by quarter turns.\n\n| turns | multiply by | x | y |\n|:---:|:---:|:---:|:---:|\n");
    const char* f[5] = {"1", "i", "-1", "-i", "1"};
    int x = 3, y = 1;
    for (int k = 0; k <= 4; ++k) { printf("| %d | %s | %d | %d |\n", k, f[k], x, y); int t = x; x = -y; y = t; }
}
