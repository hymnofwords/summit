#include <iostream>
#include "sat.hpp"
int main(){
    int n,m;std::cin>>n>>m;TwoSat ts(n);
    while(m--){int a,b;std::cin>>a>>b;ts.clause(signed_literal(a),signed_literal(b));}
    std::cout<<(ts.solve()?"YES":"NO")<<'\n';
}