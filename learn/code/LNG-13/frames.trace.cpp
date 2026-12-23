#include <iostream>
#include <string>
#include <vector>
using namespace std;

vector<string> frames;

void row(const string& event) {
    cout << "| " << event << " | ";
    for (size_t i = 0; i < frames.size(); ++i) cout << (i ? ", " : "") << frames[i];
    cout << " |\n";
}

int triple(int x) {
    frames.push_back("triple(x=" + to_string(x) + ")");
    row("call triple");
    int result = 3 * x;
    frames.pop_back();
    return result;
}

int scoreOf(int n) {
    frames.push_back("scoreOf(n=" + to_string(n) + ")");
    row("call scoreOf");
    int t = triple(n + 1);
    row("triple returns " + to_string(t));
    frames.pop_back();
    return t - 1;
}

int main() {
    cout << "| what happens | frames on the stack, oldest first |\n|---|---|\n";
    frames.push_back("main");
    row("program starts");
    int s = scoreOf(4);
    row("scoreOf returns " + to_string(s));
}
