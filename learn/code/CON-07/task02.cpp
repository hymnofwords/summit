#include <bits/stdc++.h>
#include "snippets.hpp"
using namespace std;
int main(){int n,q;cin>>n>>q;Fenwick f(n);for(int i=0;i<n;++i){I64 x;cin>>x;f.add(i,x);}while(q--){int op,i;I64 x;cin>>op>>i>>x;if(op==1)f.add(i,x);else cout<<f.range(i,static_cast<int>(x))<<'\n';}}