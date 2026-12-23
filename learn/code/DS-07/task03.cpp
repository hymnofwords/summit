#include <bits/stdc++.h>
#include "range.hpp"
using namespace std;
int main(){int n;cin>>n;vector<I64>a(n);for(auto&x:a)cin>>x;cout<<inversions(a)<<'\n';}