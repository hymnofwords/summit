#include <bits/stdc++.h>
using namespace std;
int main(){
    string s;cin>>s;int t=0;
    for(size_t i=0;i<s.size();++i) t+=(s[i]-'0')*((s.size()-i)%2?1:3);
    int c=0;while((t+c)%10!=0)++c;
    cout<<s.size()<<' '<<c<<'\n';
}
