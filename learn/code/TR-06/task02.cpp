#include <iostream>
#include "merging.hpp"
int main(){
    int n;std::cin>>n;std::vector<std::vector<int>>g(n);
    for(int u=1;u<n;++u){int p;std::cin>>p;g[p].push_back(u);g[u].push_back(p);}
    Tree t(g);
    std::vector<I64>a(n);for(auto&x:a)std::cin>>x;auto keys=a;
    std::sort(keys.begin(),keys.end());keys.erase(std::unique(keys.begin(),keys.end()),keys.end());
    std::vector<int>co(n);
    for(int u=0;u<n;++u)co[u]=static_cast<int>(std::lower_bound(keys.begin(),keys.end(),a[u])-keys.begin());
    auto ans=sack_distinct(t,g,co,static_cast<int>(keys.size()));
    for(int u=0;u<n;++u)std::cout<<(u?" ":"")<<ans[u];
    std::cout<<'\n';
}