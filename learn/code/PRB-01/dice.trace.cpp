#include <bits/stdc++.h>
using namespace std;
int main() {
    int ways[13] = {};
    for (int a = 1; a <= 6; ++a) for (int b = 1; b <= 6; ++b) ++ways[a + b];
    printf("Two dice: the 36 outcomes grouped by their sum.\n\n| sum | ordered outcomes | count | probability |\n|:---:|:---|:---:|:---:|\n");
    for (int s = 2; s <= 12; ++s) {
        string list;
        for (int a = 1; a <= 6; ++a) if (s - a >= 1 && s - a <= 6) list += (list.empty() ? "" : " ") + to_string(a) + "+" + to_string(s - a);
        printf("| %d | %s | %d | %d/36 |\n", s, list.c_str(), ways[s], ways[s]);
    }
}
