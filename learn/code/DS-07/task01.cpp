#include <bits/stdc++.h>
#include "range.hpp"
using namespace std;
int main(){int n,q;cin>>n>>q;vector<I64>a(n);for(auto&x:a)cin>>x;auto p=prefix_sums(a);SparseMin s(a);while(q--){int l,r;cin>>l>>r;cout<<static_sum(p,l,r)<<' '<<s.query(l,r)<<'\n';}}