#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    printf("An array of four cells. Changing cell 3 copies one path from the root.\n\n| node range | old version | new version |\n|:---:|:---:|:---:|\n");
    printf("| 1..4 | R | copied |\n| 1..2 | A | shared |\n| 3..4 | B | copied |\n| 3 | C | copied |\n| 4 | D | shared |\n\nThree nodes are new; everything else is shared.\n");
}
