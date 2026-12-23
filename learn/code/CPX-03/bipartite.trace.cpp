#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Workers a, b, c and jobs 1, 2, 3. Edges a-1, a-2, b-1, c-2, c-3.\n\n| worker | augmenting path used | matching size |\n|:---:|:---:|:---:|\n");
    printf("| a | a to 1 | 1 |\n| b | b to 1, a moves to 2 | 2 |\n| c | c to 2, a tries 1 (held by b), then c takes 3 | 3 |\n");
}
