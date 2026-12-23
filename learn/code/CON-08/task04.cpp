#include <bits/stdc++.h>
using namespace std;
bool fails(const vector<long long>&a){long long pref=0,old=LLONG_MIN,ending=a[0],best=a[0];for(long long x:a){pref+=x;old=max(old,pref);}for(size_t i=1;i<a.size();++i){ending=max(a[i],ending+a[i]);best=max(best,ending);}return old!=best;}
int main(){int n;cin>>n;vector<long long>a(n);for(auto&x:a)cin>>x;if(n<2||!fails(a)){cout<<0<<'\n';return 0;}for(int i=0;i<n;++i){auto b=a;b.erase(b.begin()+i);if(fails(b)){cout<<i+1<<'\n';return 0;}}cout<<0<<'\n';}