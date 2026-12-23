// Smallest string with separated ones, teaching version.
// Input: n and k. Output the lexicographically smallest string of n characters '0' and '1' that has exactly k ones, no
// two of them next to each other. Print -1 if there is none.
#include <iostream>
#include <string>
using namespace std;
// [region solve]
string smallestSeparated(int n, int k) {
    if (k == 0) return string(n, '0');
    if (2 * k - 1 > n) return "-1";                          // k ones need k - 1 zeros between them
    // To be small the string wants zeros first, so push the ones as far right as they can go: 1 at the last place,
    // then every second place going left. The first n - (2k - 1) characters are free and become zeros.
    string s(n - (2 * k - 1), '0');
    for (int i = 0; i < k - 1; ++i) s += "10";
    s += '1';
    return s;
}
// [endregion]

int main() {
    int n, k;
    cin >> n >> k;
    cout << smallestSeparated(n, k) << "\n";
}
