// LNG-06.06 Trace: the test table. Expected answers come from the statement's rules, then the buggy program runs.
#include <bits/stdc++.h>
using namespace std;
int main() {
    auto expected = [](int age, int student) {
        int p = 900;
        if (student == 1) p = min(p, 700);
        if (age < 12) p = min(p, 600);
        if (age >= 65) p = min(p, 500);
        return p;
    };
    auto buggy = [](int age, int student) {
        if (age <= 12) return 600;
        else if (age > 65) return 500;
        else if (student == 1) return 700;
        return 900;
    };
    struct T { int age, student; string why; };
    vector<T> tests = {{8, 0, "sample 1"}, {30, 1, "sample 2"}, {40, 0, "sample 3"},
                       {11, 0, "below the child limit"}, {12, 0, "at the child limit"}, {13, 1, "above it, student"},
                       {64, 0, "below the senior limit"}, {65, 0, "at the senior limit"}, {66, 1, "above it, student"},
                       {10, 1, "child and student"}};
    cout << "| Input | Why this test | Expected | Program printed | |\n|---|---|---:|---:|---|\n";
    for (auto& t : tests) {
        int e = expected(t.age, t.student), g = buggy(t.age, t.student);
        cout << "| `" << t.age << " " << t.student << "` | " << t.why << " | " << e << " | " << g << " | " << (e == g ? "ok" : "**wrong**") << " |\n";
    }
}
