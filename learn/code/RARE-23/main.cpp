#include "puzzles.hpp"
#include <iostream>
int main(){
 int h,n,k,f;std::cin>>h>>n>>k>>f;std::vector<int>a(n);for(int &v:a)std::cin>>v;
 std::vector<std::vector<int>>pegs(3);for(int i=h;i>0;--i)pegs[0].push_back(i);
 U64 moves=0;bool ok=true;
 hanoi(h,0,2,1,[&](int u,int v){if(pegs[u].empty()||(!pegs[v].empty()&&pegs[u].back()>pegs[v].back())){ok=false;return;}pegs[v].push_back(pegs[u].back());pegs[u].pop_back();++moves;});
 if(!ok||pegs[2].size()!=static_cast<std::size_t>(h)||moves!=hanoi_count(h))return 2;
 auto copy=a;auto flips=pancake_sort(copy);if(!std::is_sorted(copy.begin(),copy.end()))return 3;
 for(int x:flips)std::reverse(a.begin(),a.begin()+x);
 if(a!=copy)return 4;
 // Recover the original stack for minimum search.
 for(auto it=flips.rbegin();it!=flips.rend();++it)std::reverse(a.begin(),a.begin()+*it);
 std::cout<<moves<<' '<<min_flips(a)<<' '<<egg_drops(f,k)<<'\n';
}
