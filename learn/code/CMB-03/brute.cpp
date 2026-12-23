#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
int main(){
    int n,k;unsigned long long r;std::cin>>n>>k>>r;
    std::vector<int> p(n);std::iota(p.begin(),p.end(),1);
    for(unsigned long long i=0;i<r;++i)std::next_permutation(p.begin(),p.end());
    for(int x:p){std::cout<<x<<' ';}std::cout<<'\n'<<r<<'\n';
    std::vector<std::vector<int>> cs;
    for(int mask=0;mask<(1<<n);++mask){
        std::vector<int> c;for(int i=0;i<n;++i)if(mask&(1<<i))c.push_back(i+1);
        if(static_cast<int>(c.size())==k)cs.push_back(c);
    }
    std::sort(cs.begin(),cs.end());for(auto& c:cs){for(int x:c)std::cout<<x<<' ';std::cout<<'\n';}
    std::vector<int> g{0};
    for(int j=0;j<n;++j){int m=static_cast<int>(g.size());for(int i=m-1;i>=0;--i)g.push_back(g[i]+(1<<j));}
    for(int i=0;i<static_cast<int>(g.size());++i)std::cout<<g[i]<<':'<<i<<' ';
    std::cout<<'\n';
}