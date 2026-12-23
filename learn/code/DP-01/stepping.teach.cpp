// Numbers whose neighbouring digits differ by at most one, teaching version.
// Input: d. Count the d-digit numbers (no leading zero) in which every two neighbouring digits differ by at most 1,
// such as 12321 or 4556, but not 1357. Output the count modulo 1000000007.
#include <iostream>
#include <vector>
using namespace std;
const long long MOD = 1000000007;
// [region solve]
long long countStepping(int digits) {
    // ending[x] = numbers of the current length whose last digit is x
    vector<long long> ending(10, 0);
    for (int x = 1; x <= 9; ++x) ending[x] = 1;              // length 1: any digit but 0
    for (int length = 2; length <= digits; ++length) {
        vector<long long> next(10, 0);
        for (int x = 0; x <= 9; ++x)
            for (int before = max(0, x - 1); before <= min(9, x + 1); ++before)   // the digit in front differs by 0 or 1
                next[x] = (next[x] + ending[before]) % MOD;
        ending.swap(next);
    }
    long long total = 0;
    for (long long c : ending) total += c;
    return total % MOD;
}
// [endregion]

int main() {
    int d;
    cin >> d;
    cout << countStepping(d) << "\n";
}
