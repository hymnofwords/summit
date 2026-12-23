#include <bits/stdc++.h>
#include "meet.hpp"
using namespace std;
int main(){int n;I64 l,r;cin>>n>>l>>r;vector<I64>a(n);for(auto&x:a)cin>>x;cout<<subset_between(a,l,r)<<'\n';}