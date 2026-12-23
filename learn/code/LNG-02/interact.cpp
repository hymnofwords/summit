// LNG-02.02 A question-and-answer program: it asks "? 50", reads the reply, then prints its answer.
// Usage: interact plain|flush|noflush
//   plain   = no fast I/O line, no flush (cin is still tied to cout)
//   flush   = fast I/O line, and the question is flushed by hand
//   noflush = fast I/O line, and nothing flushes the question
// [region interact]
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    string mode = argc > 1 ? argv[1] : "plain";
    if (mode != "plain") {
        ios::sync_with_stdio(false);
        cin.tie(nullptr);
    }
    cout << "? 50\n";
    if (mode == "flush") cout.flush();  // or: cout << "? 50" << endl;
    string reply;
    cin >> reply;                       // waits for the judge's reply
    cout << "! got " << reply << "\n";
}
// [endregion]
