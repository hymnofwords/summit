#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    vector<array<int, 3>> e{{0, 1, 3}, {1, 2, 1}, {2, 3, 3}, {0, 3, 1}, {1, 3, 1}};
    puts("| side without vertex 0 | crossing edges | weight |");
    puts("|:---|:---|:---:|");
    for (int mask = 2; mask < 16; mask += 2) {
        string side, cross;
        int total = 0;
        for (int v = 0; v < 4; ++v)
            if (mask >> v & 1) side += (side.empty() ? "" : ",") + to_string(v);
        for (auto [a, b, c] : e)
            if ((mask >> a & 1) != (mask >> b & 1)) cross += (cross.empty() ? "" : " ") + to_string(a) + "-" + to_string(b), total += c;
        printf("| {%s} | %s | %d |\n", side.c_str(), cross.c_str(), total);
    }
}
