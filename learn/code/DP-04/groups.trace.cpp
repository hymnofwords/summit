#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("All non-empty submasks of 1011 (items 0, 1, 3), in the order the loop visits them.\n\n| step | sub (binary) | items | what is left |\n|:---:|:---:|:---|:---:|\n");
    int m = 11, step = 0;
    auto bits = [](int x) { string s; for (int j = 3; j >= 0; --j) s += (x >> j & 1) ? '1' : '0'; return s; };
    for (int g = m; g; g = (g - 1) & m) {
        string l; for (int j = 0; j < 4; ++j) if (g >> j & 1) l += (l.empty() ? "" : ", ") + to_string(j);
        printf("| %d | %s | %s | %s |\n", ++step, bits(g).c_str(), l.c_str(), bits(m ^ g).c_str());
    }
    printf("\nSeven steps for three items: 2 to the power 3, minus the empty set.\n");
}
