#include <bits/stdc++.h>
#include "snippets.hpp"
using namespace std;
int main(){int n,q;cin>>n>>q;Choose c(n);while(q--){int a,b;cin>>a>>b;cout<<c.get(a,b)<<'\n';}}