#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Entry { string name; int grade, points; };

int main() {
    vector<Entry> v{{"ann", 2, 7}, {"bob", 1, 5}, {"cid", 2, 9}, {"dee", 1, 7}, {"eve", 1, 5}};
    auto row = [&](const string& what) {
        cout << "| " << what;
        for (const Entry& e : v) cout << " | " << e.name << " " << e.grade << "/" << e.points;
        cout << " |\n";
    };
    cout << "| step | 1 | 2 | 3 | 4 | 5 |\n|---|---|---|---|---|---|\n";
    row("input (grade/points)");
    stable_sort(v.begin(), v.end(), [](const Entry& a, const Entry& b) { return a.points > b.points; });
    row("after pass 1: points, highest first");
    stable_sort(v.begin(), v.end(), [](const Entry& a, const Entry& b) { return a.grade < b.grade; });
    row("after pass 2: grade, lowest first");
}
