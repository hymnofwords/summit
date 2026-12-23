// The secret word, teaching version, with a pretend judge.
// Hidden input (stdin): a secret string of n letters, each 'a' or 'b'. The solution may ask "? w" for any string w of n
// letters 'a' and 'b'; the judge answers the number of positions where w and the secret have the same letter.
// At most n questions. The solution finishes with "! s" where s is the secret.
#include <iostream>
#include <string>
#include "judge.h"
using namespace std;
// [region solve]
void solve(istream& in, ostream& out, int n) {
    string all(n, 'a');
    out << "? " << all << endl;
    int aCount;
    in >> aCount;                                            // matches of "aaa...a" = the number of 'a' in the secret
    string secret(n, '?');
    int seenA = 0;
    for (int i = 0; i + 1 < n; ++i) {                        // the last letter is found without a question
        string probe = all;
        probe[i] = 'b';                                      // differs from the baseline in one place only
        out << "? " << probe << endl;
        int matches;
        in >> matches;
        // The baseline matched here iff the secret has 'a' at i. The probe loses that match if so, and gains one if not.
        secret[i] = (matches == aCount - 1) ? 'a' : 'b';
        seenA += secret[i] == 'a';
    }
    secret[n - 1] = (aCount - seenA > 0) ? 'a' : 'b';        // whatever 'a' is still missing must be in the last place
    out << "! " << secret << endl;
}
// [endregion]

int main() {
    string secret;
    cin >> secret;
    int n = (int)secret.size();
    string reported;
    LocalJudge judge([&](const string& line) -> vector<string> {
        string word = line.substr(2);
        if (line[0] == '?') {
            int same = 0;
            for (int i = 0; i < n; ++i) same += word[i] == secret[i];
            return {to_string(same)};
        }
        reported = word;
        return {};
    });
    solve(judge.in, judge.out, n);
    if (judge.starved || judge.lines > n + 1) return 1;
    cout << reported << "\n";
}
