#include <bits/stdc++.h>
#include "judge.h"
using namespace std;
// Six ways to send the query "? 5" and then read the reply. Does the reply ever arrive?
struct Way {
    const char* how;
    bool tied;
    function<void(ostream&)> send;
};
int main() {
    vector<Way> ways = {
        {"`out << \"? 5\" << endl`", false, [](ostream& o) { o << "? 5" << endl; }},
        {"`out << \"? 5\\n\" << flush`", false, [](ostream& o) { o << "? 5\n" << flush; }},
        {"`out << \"? 5\\n\"; out.flush();`", false, [](ostream& o) { o << "? 5\n"; o.flush(); }},
        {"`out << unitbuf` once, then `out << \"? 5\\n\"`", false, [](ostream& o) { o << unitbuf << "? 5\n"; }},
        {"`out << \"? 5\\n\"` and cin tied to cout (the default)", true, [](ostream& o) { o << "? 5\n"; }},
        {"`out << \"? 5\\n\"` after `cin.tie(nullptr)`", false, [](ostream& o) { o << "? 5\n"; }},
        {"`out << \"? 5\" << flush` (no newline)", false, [](ostream& o) { o << "? 5" << flush; }},
    };
    printf("| how the line is sent | reply arrives | lines the judge saw | flushes |\n|---|---|---:|---:|\n");
    for (const Way& w : ways) {
        LocalJudge judge([](const string&) -> vector<string> { return {"ok"}; });
        judge.tie(w.tied);
        w.send(judge.out);
        string reply;
        judge.in >> reply;
        printf("| %s | %s | %d | %d |\n", w.how, judge.starved ? "**no: the program waits for ever**" : "yes", judge.lines, judge.flushes);
    }
    printf("\nA line is delivered only when it has been flushed and ends with a newline. Reading from cin flushes cout by itself only while the two are tied, which is the default and is switched off by the common fast-input preamble.\n");
}
