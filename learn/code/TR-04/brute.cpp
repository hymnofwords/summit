#include <iostream>
#include <vector>
#include <set>
int main(){
    int n,q;std::cin>>n>>q;std::vector<int>p(n,-1);for(int v=1;v<n;++v)std::cin>>p[v];
    std::vector<long long>a(n);for(auto&x:a)std::cin>>x;
    auto desc=[&](int u,int v){while(v!=-1&&v!=u)v=p[v];return v==u;};
    for(int u=0;u<n;++u){std::set<long long>s;for(int v=0;v<n;++v)if(desc(u,v))s.insert(a[v]);std::cout<<s.size()<<' ';}
    std::cout<<'\n';
    while(q--){int z,u;std::cin>>z>>u;if(z==1)std::cin>>a[u];else{
        long long s=0,r=0;for(int v=0;v<n;++v)if(desc(u,v))s+=a[v];
        for(int v=u;v!=-1;v=p[v])r+=a[v];
        std::cout<<s<<' '<<r<<'\n';}}
}
