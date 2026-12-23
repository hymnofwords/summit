#include <bits/stdc++.h>
using namespace std;

int main() {
    // two phones, 100 floors, the lowest breaking floor (hidden) is 64
    int n = 100, p = 64, x = 0;
    while (x * (x + 1) / 2 < n) ++x;
    printf("Two phones, %d floors, budget x = %d. The first breaking floor is %d, unknown to the solver.\n\n", n, x, p);
    printf("| drop | phone | floor | result | floors still possible | drops left |\n|---:|---|---:|---|---|---:|\n");
    int lastSafe = 0, step = x, first = n + 1, used = 0;
    auto row = [&](const char* phone, int f, bool b) {
        printf("| %d | %s | %d | %s | %d..%d | %d |\n", used, phone, f, b ? "break" : "safe", lastSafe + 1, first, x - used);
    };
    while (lastSafe < n) {
        int f = min(n, lastSafe + step);
        ++used;
        if (f >= p) { first = f; row("first", f, true); break; }
        lastSafe = f; --step; row("first", f, false);
    }
    while (lastSafe + 1 < first) {
        int f = lastSafe + 1;
        ++used;
        if (f >= p) { first = f; row("second", f, true); break; }
        lastSafe = f; row("second", f, false);
    }
    printf("\nAnswer %d after %d drops.\n", first, used);
}
