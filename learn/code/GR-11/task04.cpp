#include <iostream>
#include "sat.hpp"
int main(){
    int n,m;std::cin>>n>>m;ThreeClauses clauses(m);
    for(auto&cl:clauses)for(int&x:cl)std::cin>>x;
    auto ans=dpll(clauses,std::vector<int>(n,-1));
    std::cout<<(ans?"YES":"NO")<<'\n';
}