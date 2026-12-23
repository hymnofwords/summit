#include <bits/stdc++.h>
using namespace std;
int main(){
    int a,d,b;cin>>a>>d>>b;
    for(int t=0;t<b;++t) if(t>=a && (t-a)%d==0) cout<<t<<'\n';
    cout<<"END "<<(b<=a?0:1+(b-a-1)/d)<<'\n';
}
