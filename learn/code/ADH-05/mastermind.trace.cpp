#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
static void show(const LocalJudge& judge) {
    printf("| step | who speaks | line |\n|---:|---|---|\n");
    int step = 0;
    for (const string& t : judge.transcript) printf("| %d | %s | `%s` |\n", ++step, t[0] == (char)62 ? "your program" : "the judge", t.substr(2).c_str());
}
// Secret abba: the all-a baseline and then one changed letter at a time.
void solve(istream& in, ostream& out, int n) {
    string all(n, 'a');
    out << "? " << all << endl;
    int aCount;
    in >> aCount;
    string secret(n, '?');
    int seenA = 0;
    for (int i = 0; i + 1 < n; ++i) {
        string probe = all;
        probe[i] = 'b';
        out << "? " << probe << endl;
        int matches;
        in >> matches;
        secret[i] = (matches == aCount - 1) ? 'a' : 'b';
        seenA += secret[i] == 'a';
    }
    secret[n - 1] = (aCount - seenA > 0) ? 'a' : 'b';
    out << "! " << secret << endl;
}
int main() {
    string secret = "abba";
    LocalJudge judge([&](const string& line) -> vector<string> {
        string word = line.substr(2);
        if (line[0] == '?') {
            int same = 0;
            for (size_t i = 0; i < secret.size(); ++i) same += word[i] == secret[i];
            return {to_string(same)};
        }
        return {};
    });
    solve(judge.in, judge.out, 4);
    printf("The secret is abba (unknown to the program). A question is any word of four letters; the reply counts the places that agree.\n\n");
    show(judge);
    printf("\nFour questions for four letters. The first one gives the number of a's, the next three read one letter each, and the last letter follows from the count.\n");
}
