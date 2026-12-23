// LNG-06.04 Check: a written-out table of the 24 hours.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int h, m; cin >> h >> m;
    int shown[24] = {12, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
    string half[24] = {"AM", "AM", "AM", "AM", "AM", "AM", "AM", "AM", "AM", "AM", "AM", "AM",
                       "PM", "PM", "PM", "PM", "PM", "PM", "PM", "PM", "PM", "PM", "PM", "PM"};
    string mm = string(1, char('0' + m / 10)) + char('0' + m % 10);
    cout << shown[h] << ":" << mm << " " << half[h] << "\n";
}
