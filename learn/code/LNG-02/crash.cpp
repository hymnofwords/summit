// LNG-02.02 Output still waiting in the buffer is lost when the program crashes.
// Usage: crash plain|fast   (fast = with the fast I/O line)
// [region crash]
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    if (argc > 1 && string(argv[1]) == "fast") {
        ios::sync_with_stdio(false);
        cin.tie(nullptr);
    }
    cout << "answer for test 1: 42\n";
    cout << "answer for test 2: 17\n";
    vector<int> empty;
    volatile int zero = (int)empty.size();  // 0, but the compiler cannot know it in advance
    cout << 100 / zero << "\n";             // division by zero: the program crashes here
}
// [endregion]
