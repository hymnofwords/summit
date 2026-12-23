// NT-01.03: digits of a number.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// [region digits-of]
// Decimal digits of n >= 0, least significant first. The number 0 has one digit.
vector<int> digitsOf(ll n) {
    vector<int> d;
    do {
        d.push_back(n % 10);
        n /= 10;
    } while (n > 0);                      // do-while, so that 0 gives {0} instead of an empty list
    return d;
}
// [endregion]

// [region digit-sum-count]
int digitSum(ll n) {
    int s = 0;
    for (; n > 0; n /= 10) s += n % 10;
    return s;
}
int digitCount(ll n) {
    int c = 1;
    for (; n >= 10; n /= 10) ++c;
    return c;
}
// [endregion]

// [region reverse-number]
// 120 becomes 21: the leading zero created by the reversal simply disappears.
ll reverseNumber(ll n) {
    ll r = 0;
    for (; n > 0; n /= 10) r = r * 10 + n % 10;
    return r;
}
// [endregion]

// [region from-digits]
// The opposite direction: digits listed most significant first become a number.
ll fromDigits(const vector<int>& msdFirst) {
    ll n = 0;
    for (int d : msdFirst) n = n * 10 + d;
    return n;
}
// [endregion]

// [region digit-at]
// Digit number i counting from the right, where i = 0 is the units digit.
int digitAt(ll n, int i) {
    for (; i > 0; --i) n /= 10;
    return n % 10;
}
// [endregion]

// [region base-digits]
// The same loop in any base b >= 2. Binary digits of 6 are 1 1 0.
vector<int> digitsInBase(ll n, int b) {
    vector<int> d;
    do {
        d.push_back(n % b);
        n /= b;
    } while (n > 0);
    reverse(d.begin(), d.end());
    return d;
}
// [endregion]

// [region digital-root]
// Repeat "replace by the digit sum" until one digit is left. Casting out nines gives it in one step.
int digitalRootLoop(ll n) {
    while (n >= 10) n = digitSum(n);
    return (int)n;
}
int digitalRootFormula(ll n) { return n == 0 ? 0 : 1 + (n - 1) % 9; }
// [endregion]

// [region smallest-with-sum]
// The smallest number with exactly len digits (no leading zero unless len is 1) whose digit sum is s.
// Fill from the right with as many 9s as possible, keep 1 back for the first digit, and give the rest to the front.
// Returns an empty string when it cannot be done.
string smallestWithSum(int len, int s) {
    if (s > 9 * len) return "";
    if (len == 1) return string(1, char('0' + s));
    if (s < 1) return "";                          // a longer number starts with a nonzero digit
    string out(len, '0');
    int left = s;
    for (int i = len - 1; i >= 1; --i) {
        int d = min(9, left - 1);
        out[i] = char('0' + d);
        left -= d;
    }
    out[0] = char('0' + left);
    return out;
}
// [endregion]

int main() {
    cout << "| n | digits (right to left) | digit sum | digit count | reversed |\n|---:|---|---:|---:|---:|\n";
    for (ll n : {0LL, 7LL, 120LL, 9045LL, 1000000000000000000LL}) {
        vector<int> d = digitsOf(n);
        string list;
        for (int x : d) list += (list.empty() ? "" : " ") + to_string(x);
        assert((int)to_string(n).size() == digitCount(n) && (int)d.size() == digitCount(n));
        int check = 0;
        for (char c : to_string(n)) check += c - '0';
        assert(check == digitSum(n));
        vector<int> msd(d.rbegin(), d.rend());
        assert(fromDigits(msd) == n);
        cout << "| " << n << " | " << list << " | " << digitSum(n) << " | " << digitCount(n) << " | " << reverseNumber(n) << " |\n";
    }
    assert(reverseNumber(120) == 21 && reverseNumber(0) == 0);
    assert(digitAt(9045, 0) == 5 && digitAt(9045, 3) == 9 && digitAt(9045, 4) == 0);
    assert(digitsInBase(6, 2) == (vector<int>{1, 1, 0}) && digitsInBase(255, 16) == (vector<int>{15, 15}));

    cout << "\nCasting out nines: a number and its digit sum leave the same remainder when divided by 9.\n\n";
    cout << "| n | digit sum | n mod 9 | digit sum mod 9 | digital root |\n|---:|---:|---:|---:|---:|\n";
    for (ll n : {38LL, 99LL, 12345LL, 987654321LL}) {
        assert(n % 9 == digitSum(n) % 9);
        cout << "| " << n << " | " << digitSum(n) << " | " << n % 9 << " | " << digitSum(n) % 9 << " | " << digitalRootLoop(n) << " |\n";
    }
    for (ll n = 0; n <= 100000; ++n) {
        assert(n % 9 == digitSum(n) % 9);
        assert(digitalRootLoop(n) == digitalRootFormula(n));
    }
    cout << "\nThe digital-root formula matched the loop for every n up to 100000.\n\n";

    // Reversal and palindromic numbers.
    int pal = 0;
    for (ll n = 1; n <= 100000; ++n) pal += reverseNumber(n) == n;
    cout << "Palindromic numbers up to 100000: " << pal << "\n\n";
    assert(pal == 9 + 9 + 90 + 90 + 900);                      // 1, 2, 3, 4 and 5 digits; 100000 is not one

    cout << "Smallest number with a given length and digit sum.\n\n| length | digit sum | smallest number |\n|---:|---:|---|\n";
    for (auto [len, s] : vector<pair<int, int>>{{3, 20}, {4, 1}, {2, 18}, {3, 27}, {2, 19}, {1, 0}, {3, 0}}) {
        string got = smallestWithSum(len, s);
        cout << "| " << len << " | " << s << " | " << (got.empty() ? "impossible" : got) << " |\n";
    }
    // brute force over every number of up to 5 digits
    for (int len = 1; len <= 5; ++len)
        for (int s = 0; s <= 9 * len + 2; ++s) {
            ll lo = len == 1 ? 0 : (ll)pow(10, len - 1), hi = (ll)pow(10, len) - 1;
            string want;
            for (ll n = lo; n <= hi && want.empty(); ++n)
                if (digitSum(n) == s) want = to_string(n);
            assert(smallestWithSum(len, s) == want);
        }
    cout << "\nThe greedy answer matched a search over every number of up to 5 digits.\n";
}
