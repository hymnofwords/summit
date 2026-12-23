// Builds runner.cpp and second-buggy.cpp, then lets the runner try five hand-made cases.
#include <bits/stdc++.h>
using namespace std;

static string capture(const string& command) {
    string out;
    FILE* pipe = popen(("\"" + command + " 2>&1\"").c_str(), "r");
    if (!pipe) return "(could not start)";
    char buf[512];
    while (fgets(buf, sizeof buf, pipe)) out += buf;
    pclose(pipe);
    for (size_t p; (p = out.find('\r')) != string::npos;) out.erase(p, 1);
    return out;
}

int main() {
    string src = __FILE__;
    string dir = src.substr(0, src.find_last_of("/\\"));
    string tmp = (filesystem::temp_directory_path() / "summit-harness-demo").string();
    filesystem::create_directories(tmp);
    string build = "g++ -std=c++20 -O2 ";
    capture(build + "\"" + dir + "/runner.cpp\" -o \"" + tmp + "/runner.exe\"");
    capture(build + "\"" + dir + "/second-buggy.cpp\" -o \"" + tmp + "/second-buggy.exe\"");
    string result = capture("\"" + tmp + "/runner.exe\" \"" + tmp + "/second-buggy.exe\" \"" + dir + "/tests\"");
    cout << "```output\n$ runner second-buggy tests\n" << result << "```\n";
}
