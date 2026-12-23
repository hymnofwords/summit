#include <bits/stdc++.h>
using namespace std;
int main() {
    int n = 9, k = 3;
    int tail = 2 * k - 1, free = n - tail;
    printf("n = %d, k = %d. The k ones need k - 1 = %d zeros between them, so the right-hand part is %d characters long: 1 0 1 0 1.\n\n", n, k, k - 1, tail);
    string s(free, '0');
    printf("| step | text so far |\n|---:|---|\n| zeros for the %d free places | %s |\n", free, s.c_str());
    for (int i = 0; i < k - 1; ++i) { s += "10"; printf("| after block %d (a one, then a zero) | %s |\n", i + 1, s.c_str()); }
    s += '1';
    printf("| last one | %s |\n", s.c_str());
    printf("\nAnswer: %s. A smaller string would need a 0 in place %d, where this one has its first 1, and then 3 separated ones would have to fit in the last 4 places. They need 5.\n", s.c_str(), free + 1);
}
