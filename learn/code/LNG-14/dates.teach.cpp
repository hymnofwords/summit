#include <bits/stdc++.h>
using namespace std;

struct Date { int day, month, year; };

bool before(const Date& a, const Date& b) {
    return tie(a.year, a.month, a.day) < tie(b.year, b.month, b.day);
}

int main() {
    Date a, b;
    cin >> a.day >> a.month >> a.year >> b.day >> b.month >> b.year;
    cout << (before(a, b) ? "first" : before(b, a) ? "second" : "same") << "\n";
}
