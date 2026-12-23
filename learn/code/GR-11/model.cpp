#include <iostream>
#include "sat.hpp"
// [region model]
int main(){
    int n,m;std::cin>>n>>m;TwoSat ts(n);
    for(int i=0;i<m;++i){
        int u,a,v,b;std::cin>>u>>a>>v>>b;
        ts.forbid(lit(u,a!=0),lit(v,b!=0));
    }
    auto result=ts.solve();
    if(!result){std::cout<<"NO\n";return 0;}
    std::cout<<"YES\n";
    for(int u=0;u<n;++u)std::cout<<(u?" ":"")<<(*result)[u];
    std::cout<<'\n';
}
// [endregion]
