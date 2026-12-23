#include <iostream>
#include <cstdlib>
#include <atcoder/twosat>
// [region acl]
int main(){
    int n,m;std::cin>>n>>m;
    atcoder::two_sat ts(n);
    for(int i=0;i<m;++i){
        int a,b;std::cin>>a>>b;
        ts.add_clause(std::abs(a)-1,a>0,std::abs(b)-1,b>0);
    }
    if(!ts.satisfiable()){
        std::cout<<"NO\n";
        return 0;
    }
    std::cout<<"YES\n";
    auto answer=ts.answer();
    for(int i=0;i<n;++i)std::cout<<(i?" ":"")<<answer[i];
    std::cout<<'\n';
}
// [endregion]
