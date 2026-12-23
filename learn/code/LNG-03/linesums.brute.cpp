#include <bits/stdc++.h>
using namespace std;
int main() {
    string all((istreambuf_iterator<char>(cin)), istreambuf_iterator<char>());
    if (!all.empty() && all.back() != '\n') all += '\n';
    long long sum = 0, cur = 0; int sign = 1;
    for (char c : all) {
        if (c == '-') sign = -1;
        else if (isdigit((unsigned char)c)) cur = cur * 10 + (c - '0');
        else { sum += sign * cur; cur = 0; sign = 1; if (c == '\n') { cout << sum << "\n"; sum = 0; } }
    }
}
