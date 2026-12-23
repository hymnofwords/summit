#include <bits/stdc++.h>
#include "big.hpp"
using namespace std;
int main(){int n,m;cin>>n>>m;Digits a(n),b(m);for(auto&x:a)cin>>x;for(auto&x:b)cin>>x;auto c=dft_coefficients(a,b);for(int i=0;i<n+m-1;++i)cout<<c[i]<<(i+1==n+m-1?'\n':' ');}