#include <iostream>
#include "grundy.hpp"
int main(){
    int n,m,k,st,p,s,d;std::cin>>n>>m>>k>>st>>p>>s>>d;
    std::vector<std::vector<int>>g(n);for(int i=0;i<m;++i){int u,v;std::cin>>u>>v;g[u].push_back(v);}
    std::vector<int>states(k);for(int&x:states)std::cin>>x;
    std::vector<U64>a(st),b(p);for(auto&x:a)std::cin>>x;for(auto&x:b)std::cin>>x;
    std::vector<int>moves(d);for(int&x:moves)std::cin>>x;
    auto sg=*grundy_dag(g);for(int x:sg)std::cout<<x<<' ';
    std::cout<<'\n';
    auto [where,to]=winning_option(g,sg,states);int total=nimber_sum(sg,states);
    bool ok=where<0?total==0:(total^sg[states[where]]^sg[to])==0;
    std::cout<<(total!=0)<<' '<<ok<<'\n';
    auto [i,take]=stair_move(a);U64 stair=stair_value(a);bool good=i<0?stair==0:take>0&&take<=a[i];
    if(i>=0){a[i]-=take;if(i>0)a[i-1]+=take;good=good&&stair_value(a)==0;}
    std::cout<<(stair!=0)<<' '<<good<<'\n';
    bool winner=misere_win(b);auto [j,remove]=misere_move(b);bool valid=j<0?(!winner||std::all_of(b.begin(),b.end(),[](U64 x){return x==0;})):remove>0&&remove<=b[j];
    if(j>=0){b[j]-=remove;valid=valid&&!misere_win(b);}
    std::cout<<winner<<' '<<valid<<'\n';
    auto sub=subtraction_grundy(s,moves);auto split=split_grundy(s);
    std::cout<<sub[s]<<' '<<split[s]<<' '<<half_grundy(s)<<'\n';
}