#include <bits/stdc++.h>
using namespace std;
int main(){
    int n;cin>>n;vector<int> a(n);
    for(int &x:a)cin>>x;
    sort(a.begin(),a.end());
    cout<<upper_bound(a.begin(),a.end(),10)-lower_bound(a.begin(),a.end(),0)<<' '<<accumulate(a.begin(),a.end(),0LL)<<' ';
    if(n) cout<<a.front()<<' '<<a.back();else cout<<"EMPTY";
    cout<<' '<<binary_search(a.begin(),a.end(),0)<<' '<<none_of(a.begin(),a.end(),[](int x){return x<0||x>10;})<<'\n';
}
