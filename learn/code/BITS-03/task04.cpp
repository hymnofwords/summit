#include <bits/stdc++.h>
#include "bits.hpp"
using namespace std;
int main(){int n,s;cin>>n>>s;vector<int>a(n);for(int&x:a)cin>>x;auto d=reachable(a,s);cout<<((d[s/64]>>(s%64))&1?"YES":"NO")<<'\n';}