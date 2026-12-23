#include <iostream>
#include <string>
using namespace std;

// [region palin]
string reversedCopy(const string& s) {
    string r = s;
    int left = 0, right = (int)r.size() - 1;
    while (left < right) {
        swap(r[left], r[right]);
        left++;
        right--;
    }
    return r;
}

bool isPalin(const string& s) {
    int left = 0, right = (int)s.size() - 1;
    while (left < right) {
        if (s[left] != s[right]) return false;
        left++;
        right--;
    }
    return true;
}
// [endregion]

int main() {
    string s;
    cin >> s;
    cout << reversedCopy(s) << ' ' << (isPalin(s) ? "YES" : "NO") << '\n';
}
