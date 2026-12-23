#include <bits/stdc++.h>
#include "mono.hpp"
using namespace std;
int main(){int n;cin>>n;vector<I64>a(n);for(auto&x:a)cin>>x;auto s=previous_smaller(a);for(int i=0;i<n;++i)cout<<s[i]<<(i+1==n?'\n':' ');}