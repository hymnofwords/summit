#include <cassert>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

// [region classify]
string classifyBox(long long w, long long h) {
    if (w <= 0 || h <= 0) return "empty";
    if (w == h) return "square";
    if (w > h) return "wide";
    return "tall";
}
// [endregion]

// [region haszero]
bool hasZero(const vector<int>& a) {
    for (int x : a) {
        if (x == 0) return true;
    }
    return false;
}
// [endregion]

// [region goodswap]
void goodSwap(int& a, int& b) {
    int tmp = a;
    a = b;
    b = tmp;
}
// [endregion]

// [region solvetpl]
void solve() {
    int n;
    cin >> n;
    vector<long long> a(n);
    for (long long& x : a) cin >> x;
    long long ans = 0;
    for (long long x : a) ans += x;
    cout << ans << '\n';
}
// [endregion]

// [region printvec]
void printVec(const vector<long long>& a, const string& sep = " ") {
    for (int i = 0; i < (int)a.size(); i++) {
        if (i > 0) cout << sep;
        cout << a[i];
    }
    cout << '\n';
}
// [endregion]

// [region clamppct]
long long clampPct(long long x, long long lo = 0, long long hi = 100) {
    if (x < lo) return lo;
    if (x > hi) return hi;
    return x;
}
// [endregion]

// [region splitproto]
// Above main(): defaults live HERE (once!)
string formatPadded(long long x, int width = 4, char fill = '0');

// Below main(): NO '= 4' or "= '0'" here!
string formatPadded(long long x, int width, char fill) {
    string sign = (x < 0) ? "-" : "";
    unsigned long long mag = (x < 0) ? (0ULL - (unsigned long long)x) : (unsigned long long)x;
    string digits = to_string(mag);
    int total = (int)sign.size() + (int)digits.size();
    return sign + (total < width ? string(width - total, fill) : "") + digits;
}
// [endregion]

// [region combo]
string formatScore(long long x, int width = 4, char fill = '0');
string formatScore(const string& label, long long x, int width = 4, char fill = '0');
// [endregion]

bool isPrime(long long x) {
    if (x < 2) return false;
    if (x % 2 == 0) return x == 2;
    for (long long d = 3; d <= x / d; d += 2)
        if (x % d == 0) return false;
    return true;
}

int digitSum(long long x) {
    unsigned long long m = x < 0 ? 0ULL - (unsigned long long)x : (unsigned long long)x;
    int s = 0;
    for (; m > 0; m /= 10) s += (int)(m % 10);
    return s;
}

long long myGcd(long long a, long long b) {
    unsigned long long ua = a < 0 ? 0ULL - (unsigned long long)a : (unsigned long long)a;
    unsigned long long ub = b < 0 ? 0ULL - (unsigned long long)b : (unsigned long long)b;
    while (ub != 0) {
        unsigned long long r = ua % ub;
        ua = ub;
        ub = r;
    }
    return (long long)ua;
}

// [region countvalid]
int countValid(const vector<long long>& a, long long target) {
    int cnt = 0;
    for (long long x : a) {
        if (isPrime(digitSum(x)) && myGcd(x, target) == 1) {
            cnt++;
        }
    }
    return cnt;
}
// [endregion]

// [region countdiv]
int countDivisors(long long x) {
    int cnt = 0;
    for (long long d = 1; d <= x / d; d++) {
        if (x % d == 0) {
            cnt++;
            if (d != x / d) cnt++;
        }
    }
    return cnt;
}
// [endregion]

// [region mylcm]
long long myLcm(long long a, long long b) {
    if (a == 0 || b == 0) return 0;
    return (a / myGcd(a, b)) * b;
}
// [endregion]

string formatScore(long long x, int width, char fill) { return formatPadded(x, width, fill); }
string formatScore(const string& label, long long x, int width, char fill) { return label + ":" + formatPadded(x, width, fill); }

int main() {
    assert(classifyBox(0, 5) == "empty" && classifyBox(4, 4) == "square");
    assert(classifyBox(7, 3) == "wide" && classifyBox(3, 7) == "tall");
    assert(hasZero({1, 0, 2}) && !hasZero({1, 2, 3}));
    int x = 3, y = 8; goodSwap(x, y); assert(x == 8 && y == 3);
    assert(clampPct(135) == 100 && clampPct(-5) == 0 && clampPct(12, 10, 11) == 11);
    assert(formatPadded(7) == "0007" && formatScore("P1", -7, 5, '.') == "P1:-...7");
    assert(countValid({1, 11, 14, 29, 35}, 12) == 2);
    assert(countDivisors(12) == 6 && countDivisors(9) == 3);
    assert(myLcm(0, 5) == 0 && myLcm(12, 18) == 36);
    // [region ifinit]
    if (long long g = myGcd(12, 18); g > 1) {
        assert(g == 6);
    }
    // [endregion]
    // [region shadowex]
    int sx = 1;
    {
        int inner = 2;
        assert(inner == 2 && sx == 1);
    }
    assert(sx == 1);
    // [endregion]
    cout << "snippets OK\n";
}
