#include <bits/stdc++.h>
using namespace std;
int main(){
    int n,g;cin>>n>>g;vector<int>a(n);for(int &x:a)cin>>x;
    for(int len=n;len>0;--len)for(int i=0;i+len<=n;++i)
        if(*min_element(a.begin()+i,a.begin()+i+len)>=g){
            cout<<len<<' '<<i+1<<'\n';return 0;
        }
    cout<<"0 0\n";
}
