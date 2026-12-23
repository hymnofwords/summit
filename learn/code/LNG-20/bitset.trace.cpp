#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Items 3 and 5: each shift-and-or adds one item to every total at once.\n\n| after | reachable totals |\n|:---:|:---|\n");
    bitset<16> can(1);
    auto show = [&](const char* when) { string s; for (int i = 0; i < 16; ++i) if (can[i]) s += (s.empty() ? "" : ", ") + to_string(i); printf("| %s | %s |\n", when, s.c_str()); };
    show("start");
    can |= can << 3; show("item 3");
    can |= can << 5; show("item 5");
}
