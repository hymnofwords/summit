// Sorting a bit string with neighbour swaps, contest version.
#include <bits/stdc++.h>
using namespace std;

int main() {
    static char buffer[200005];
    scanf("%s", buffer);
    // [region snippet]
    long long ones = 0, pairs = 0;
    for (char* p = buffer; *p; ++p) {
        if (*p == '1') ++ones;
        else pairs += ones;
    }
    // [endregion]
    printf("%lld\n", pairs);
}
