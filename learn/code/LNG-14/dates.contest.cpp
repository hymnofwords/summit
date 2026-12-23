#include <bits/stdc++.h>
using namespace std;

struct Date {
    int year, month, day;
    auto operator<=>(const Date&) const = default;
};

int main() {
    Date a, b;
    cin >> a.day >> a.month >> a.year >> b.day >> b.month >> b.year;
    auto c = a <=> b;
    cout << (c < 0 ? "first" : c > 0 ? "second" : "same") << "\n";
}
