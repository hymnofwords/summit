#include <iostream>
#include <atcoder/twosat>
#include "sat.hpp"
int main(){
    int n,m,k;std::cin>>n>>m>>k;
    TwoSat ts(n);atcoder::two_sat acl(n);std::vector<std::array<int,2>>f(m);
    for(auto&[a,b]:f){std::cin>>a>>b;ts.clause(signed_literal(a),signed_literal(b));acl.add_clause(std::abs(a)-1,a>0,std::abs(b)-1,b>0);}
    ThreeClauses three(k);for(auto&cl:three)for(int&x:cl)std::cin>>x;
    auto a=ts.solve();bool b=acl.satisfiable();auto c=dpll(three,std::vector<int>(n,-1));
    std::cout<<a.has_value()<<' '<<(!a||check_formula(f,*a))<<' '<<b<<' '<<(!b||check_formula(f,acl.answer()))<<' '<<c.has_value()<<' '<<(!c||check_formula(three,*c))<<'\n';
}