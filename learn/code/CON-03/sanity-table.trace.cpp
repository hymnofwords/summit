// Compiles sanity.cpp twice (plain release and the checking build), runs five mistakes in each,
// and prints what happened.
#include <bits/stdc++.h>
using namespace std;

static pair<string, int> capture(const string& command) {
    string out;
    FILE* pipe = popen(("\"" + command + " 2>&1\"").c_str(), "r");
    if (!pipe) return {"(could not start)", -1};
    char buf[512];
    while (fgets(buf, sizeof buf, pipe)) out += buf;
    int status = pclose(pipe);
    for (size_t p; (p = out.find('\r')) != string::npos;) out.erase(p, 1);
    return {out, status};
}

int main() {
    string src = __FILE__;
    string dir = src.substr(0, src.find_last_of("/\\"));
    string tmp = (filesystem::temp_directory_path() / "summit-sanity-demo").string();
    filesystem::create_directories(tmp);
    string file = "\"" + dir + "/sanity.cpp\"";
    capture("g++ -std=c++20 -O2 " + file + " -o \"" + tmp + "/release.exe\"");
    capture("g++ -std=c++20 -O1 -g -D_GLIBCXX_DEBUG -D_GLIBCXX_DEBUG_PEDANTIC -fsanitize=undefined "
            "-fsanitize-undefined-trap-on-error " + file + " -o \"" + tmp + "/checking.exe\"");
    struct Mistake { string name; string args; };
    vector<Mistake> list = {
        {"`int` overflow: 2147483647 + 1", "1 1"},
        {"shift by 40 bits: `1 << 40`", "2 40"},
        {"`vector` read at index 5 of 5", "3 5"},
        {"plain array `a[5]` of 5", "4 5"},
        {"heap array read through a pointer", "5 5"}};
    auto describe = [](const pair<string, int>& r) {
        if (r.second == 0) {
            string text = r.first;
            while (!text.empty() && text.back() == '\n') text.pop_back();
            return "ran on: " + text;
        }
        char code[32];
        snprintf(code, sizeof code, "0x%08X", (unsigned)r.second);
        string first = r.first.substr(0, r.first.find('\n'));
        return string(first.rfind("Error:", 0) == 0 || first.find("debug/") != string::npos ? "stopped with a message" : "stopped, no message") +
               " (exit code " + (r.second == 3 ? string("3") : string(code)) + ")";
    };
    cout << "| mistake | plain `-O2` build | checking build |\n|---|---|---|\n";
    for (auto& m : list) {
        auto a = capture("\"" + tmp + "/release.exe\" " + m.args);
        auto b = capture("\"" + tmp + "/checking.exe\" " + m.args);
        cout << "| " << m.name << " | " << describe(a) << " | " << describe(b) << " |\n";
    }
}
