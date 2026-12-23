#include <bits/stdc++.h>
#include "bits.hpp"
using namespace std;
int main(){int n;Word t;cin>>n>>t;vector<Word>a(n);for(auto&x:a)cin>>x;cout<<count_ranges(a,t,true)<<'\n';}