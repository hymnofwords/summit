#include <iostream>
#include <string>
using namespace std;

int main() {
    string s = "hello";
    int l = 0, r = (int)s.size() - 1, step = 0;
    cout << "| Step | l | r | Before | Swap | After |\n|---:|---:|---:|---|---|---|\n";
    while (l < r) {
        string before = s;
        char cl = s[l], cr = s[r];
        swap(s[l], s[r]);
        cout << "| " << ++step << " | " << l << " | " << r << " | `" << before << "` | `" << cl << "` ↔ `" << cr << "` | `" << s << "` |\n";
        l++;
        r--;
    }
    cout << "| stop | " << l << " | " << r << " | `" << s << "` | `l >= r` | `" << s << "` |\n";
}
