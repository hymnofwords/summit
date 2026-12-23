#include <bits/stdc++.h>
using namespace std;
int main(){
    int n,c;cin>>n>>c;vector<int>a(n);for(int&x:a)cin>>x;
    int k=0;
    for(;k<n;++k){
        int used=0;
        for(int i=0;i<=k;++i)used+=max(0,a[i]);
        if(a[k]==0||used>c)break;
    }
    int cnt=0;
    for(int i=0;i<k;++i)if(a[i]>0){++cnt;c-=a[i];}
    cout<<cnt<<' '<<c<<' '<<(k==n?0:k+1)<<'\n';
}
