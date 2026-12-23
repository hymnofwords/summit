#include <iostream>
#include "sat.hpp"
int main(){
    int n,m;std::cin>>n>>m;TwoSat ts(n);
    while(m--){int a,b;std::cin>>a>>b;ts.clause(signed_literal(a),signed_literal(b));}
    auto result=ts.solve();if(!result){std::cout<<"NO\n";return 0;}
    std::cout<<"YES\n";
    for(int i=0;i<n;++i)std::cout<<(i?" ":"")<<(*result)[i];
    std::cout<<'\n';
}