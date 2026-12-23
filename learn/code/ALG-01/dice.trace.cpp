#include <bits/stdc++.h>
using namespace std;
int main() {
    printf("Each value is the sum of the previous six.\n\n| n | terms added | ways |\n|:---:|:---|:---:|\n| 0 | the empty sequence | 1 |\n");
    vector<long long> f = {1};
    for (int n = 1; n <= 8; ++n) {
        long long s = 0; string terms;
        for (int k = 1; k <= 6 && k <= n; ++k) { s += f[n - k]; terms += (terms.empty() ? "" : " + ") + to_string(f[n - k]); }
        f.push_back(s);
        printf("| %d | %s | %lld |\n", n, terms.c_str(), s);
    }
}
