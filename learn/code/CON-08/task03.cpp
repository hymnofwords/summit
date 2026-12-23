#include <bits/stdc++.h>
using namespace std;
int main(){int n,m;cin>>n>>m;vector<long long>a(n),b(m);for(auto&x:a)cin>>x;for(auto&x:b)cin>>x;for(int i=0;i<min(n,m);++i)if(a[i]!=b[i]){cout<<i+1<<'\n';return 0;}cout<<(n==m?0:min(n,m)+1)<<'\n';}