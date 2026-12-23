// LNG-06.06 Check: a table of every age from 1 to 120, filled by the statement's rules one by one.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int age, student; cin >> age >> student;
    vector<int> price(121, 900);
    for (int a = 1; a <= 120; a++) {
        if (student == 1) price[a] = 700;
        if (a < 12 && price[a] > 600) price[a] = 600;
        if (a >= 65) price[a] = 500;
    }
    cout << price[age] << "\n";
}
