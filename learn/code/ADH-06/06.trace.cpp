#define NO_MAIN
#include "06.teach.cpp"
int main() {
    vector<int> h{2, 4, 1, 3, 3};
    auto done = strokes(h);
    cout << "Heights: 2 4 1 3 3.\n\n| Column | Height | Change | Open left ends after | Strokes finished here |\n|---|---|---|---|---|\n";
    vector<int> open;
    int prev = 0;
    for (int i = 0; i <= 5; ++i) {
        int cur = i < 5 ? h[i] : 0;
        string closed;
        while (static_cast<int>(open.size()) < cur) open.push_back(i);
        while (static_cast<int>(open.size()) > cur) {
            closed += "[" + to_string(open.back() + 1) + ", " + to_string(i) + "] ";
            open.pop_back();
        }
        cout << "| " << (i < 5 ? to_string(i + 1) : string("end")) << " | " << cur << " | " << (cur - prev >= 0 ? "+" : "") << cur - prev << " | ";
        for (int x : open) cout << x + 1 << ' ';
        cout << "| " << closed << "|\n";
        prev = cur;
    }
    cout << "\nStrokes used: " << done.size() << ".\n";
}
