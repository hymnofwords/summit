#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
static void show(const LocalJudge& judge) {
    printf("| step | who speaks | line |\n|---:|---|---|\n");
    int step = 0;
    for (const string& t : judge.transcript) printf("| %d | %s | `%s` |\n", ++step, t[0] == (char)62 ? "your program" : "the judge", t.substr(2).c_str());
}
// The five numbers 8 3 9 1 6: the smallest by comparisons, champion against challenger.
void solve(istream& in, ostream& out) {
    int n;
    in >> n;
    int champion = 1;
    for (int challenger = 2; challenger <= n; ++challenger) {
        out << "? " << challenger << " " << champion << endl;
        int smaller;
        in >> smaller;
        if (smaller == 1) champion = challenger;
    }
    out << "! " << champion << endl;
}
int main() {
    vector<int> a = {8, 3, 9, 1, 6};
    LocalJudge judge([&](const string& line) -> vector<string> {
        if (line[0] == '?') {
            int i, j;
            sscanf(line.c_str() + 2, "%d %d", &i, &j);
            return {a[i - 1] < a[j - 1] ? "1" : "0"};
        }
        return {};
    });
    judge.send("5");
    solve(judge.in, judge.out);
    printf("The hidden numbers are 8 3 9 1 6. A question `? i j` is answered 1 when the i-th number is smaller than the j-th.\n\n");
    show(judge);
    printf("\nFour questions found the smallest of five numbers: n - 1 is the least any method can use, because every number except the winner has to lose at least one comparison.\n");
}
