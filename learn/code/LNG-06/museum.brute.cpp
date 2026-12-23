// LNG-06.02 Check: collects every price whose rule fits and takes the lowest, as the statement says.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int age, student, day; cin >> age >> student >> day;
    bool weekend = day >= 6;
    vector<int> fit;
    if (age < 6) fit.push_back(0);
    if (age >= 6 && age < 18) fit.push_back(4);
    if (student == 1) fit.push_back(weekend ? 7 : 5);
    if (age >= 65) fit.push_back(7);
    fit.push_back(weekend ? 13 : 10);
    cout << *min_element(fit.begin(), fit.end()) << "\n";
}
