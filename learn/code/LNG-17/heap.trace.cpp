#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<long long> len = {4, 1, 7, 2};
    priority_queue<long long, vector<long long>, greater<>> pq(len.begin(), len.end());
    cout << "| step | smallest two | cost of joining | total so far | heap afterwards |\n|---:|---|---:|---:|---|\n";
    long long total = 0;
    int step = 0;
    while (pq.size() > 1) {
        long long a = pq.top(); pq.pop();
        long long b = pq.top(); pq.pop();
        total += a + b;
        pq.push(a + b);
        priority_queue<long long, vector<long long>, greater<>> copy = pq;
        string rest;
        while (!copy.empty()) { rest += (rest.empty() ? "" : " ") + to_string(copy.top()); copy.pop(); }
        cout << "| " << ++step << " | " << a << " and " << b << " | " << a + b << " | " << total << " | " << rest << " |\n";
    }
}
