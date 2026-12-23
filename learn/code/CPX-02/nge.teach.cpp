// Input: n, then n numbers. Output: for each, the 1-based position of the next strictly greater number, or 0.
#include <bits/stdc++.h>
using namespace std;
// [region solve]
vector<int> nextGreater(const vector<int>& a) {
    vector<int> answer(a.size(), 0), waiting;      // positions still waiting for a bigger value
    for (int i = 0; i < (int)a.size(); ++i) {
        while (!waiting.empty() && a[waiting.back()] < a[i]) {
            answer[waiting.back()] = i + 1;
            waiting.pop_back();
        }
        waiting.push_back(i);
    }
    return answer;
}
// [endregion]
int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (auto& x : a) cin >> x;
    for (int p : nextGreater(a)) cout << p << " ";
    cout << "\n";
}
