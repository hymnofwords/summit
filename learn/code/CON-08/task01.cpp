#include <bits/stdc++.h>
using namespace std;
int main(){int n,m;cin>>n>>m;bool valid=n>=1&&n<=25&&m==n;for(int i=0;i<m;++i){long long x;cin>>x;valid=valid&&x>=-1000000000LL&&x<=1000000000LL;}cout<<(valid?"VALID":"INVALID")<<'\n';}