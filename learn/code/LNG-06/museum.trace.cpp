// LNG-06.02 Trace: one visitor for each leaf of the museum tree, with the questions the program really asked.
#include <bits/stdc++.h>
using namespace std;
int main() {
    struct V { int age, student, day; };
    vector<V> visitors = {{4, 1, 3}, {15, 1, 6}, {30, 1, 6}, {30, 1, 2}, {70, 0, 7}, {40, 0, 6}, {40, 0, 2}, {70, 1, 2}};
    const char* dayName[8] = {"", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"};
    cout << "| Age | Student | Day | Questions asked, in order | Price |\n|---:|---|---|---|---:|\n";
    for (auto& v : visitors) {
        string path;
        auto ask = [&](const string& q, bool answer) {
            if (!path.empty()) path += " → ";
            path += q + " " + (answer ? "**yes**" : "no");
            return answer;
        };
        bool weekend = v.day >= 6;
        int price;
        if (ask("under 6?", v.age < 6)) {
            price = 0;
        } else if (ask("under 18?", v.age < 18)) {
            price = 4;
        } else {
            if (ask("student?", v.student == 1)) {
                price = ask("weekend?", weekend) ? 7 : 5;
            } else if (ask("65 or more?", v.age >= 65)) {
                price = 7;
            } else {
                price = ask("weekend?", weekend) ? 13 : 10;
            }
        }
        cout << "| " << v.age << " | " << (v.student ? "yes" : "no") << " | " << dayName[v.day] << " | " << path << " | " << price << " |\n";
    }
}
