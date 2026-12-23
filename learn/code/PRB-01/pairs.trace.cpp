#include <bits/stdc++.h>
using namespace std;
int main() {
    string w = "AABB";
    string s = w;
    printf("All distinct orders of AABB and their equal neighbours.\n\n| order | equal neighbouring pairs |\n|:---:|:---:|\n");
    int total = 0, n = 0;
    do {
        int e = 0; for (int i = 0; i + 1 < 4; ++i) e += s[i] == s[i + 1];
        printf("| %s | %d |\n", s.c_str(), e); total += e; ++n;
    } while (next_permutation(s.begin(), s.end()));
    printf("\nTotal %d over %d equally likely orders.\n", total, n);
}
